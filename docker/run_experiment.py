"""Real BOLT end-to-end experiments; raw samples and mandatory correctness gates."""
import csv
import hashlib
import json
import os
from pathlib import Path
import platform
import random
import shutil
import struct
import subprocess
import time

ROOT = Path(os.environ.get("WORK", "/work")).resolve()
RESULTS = Path(os.environ.get("RESULTS", ROOT / "results")).resolve()
SCRIPTS = Path(__file__).resolve().parent
REPEAT = int(os.environ.get("REPEAT", "15"))
ITERS = int(os.environ.get("ITERS", "40000000"))
PROFILE_ITERS = int(os.environ.get("PROFILE_ITERS", "4000000"))
WORKLOADS = os.environ.get("WORKLOADS", "skewed flat small branchy footprint").split()
VARIANTS = ["baseline", "ext_tsp", "single", "refined"]


def run(args, log=None):
    if log:
        with Path(log).open("w") as f:
            subprocess.run(list(map(str, args)), stdout=f, stderr=subprocess.STDOUT, check=True)
    else:
        return subprocess.check_output(list(map(str, args)), text=True).strip()


def executable_digest(path):
    """Hash ELF64 SHF_ALLOC contents/addresses and entry, excluding provenance.

    .note.bolt_info embeds the different command lines; whole-file hashes
    would mistake those metadata changes for executable changes.
    """
    blob = Path(path).read_bytes()
    assert blob[:6] == b"\x7fELF\x02\x01"
    shoff = struct.unpack_from("<Q", blob, 40)[0]
    entsize, count, stridx = struct.unpack_from("<HHH", blob, 58)
    sections = [struct.unpack_from("<IIQQQQIIQQ", blob, shoff + i * entsize) for i in range(count)]
    strings = sections[stridx]
    names = blob[strings[4]:strings[4] + strings[5]]
    digest = hashlib.sha256()
    for s in sections:
        name = names[s[0]:].split(b"\0", 1)[0]
        if s[2] & 2 and name != b".note.bolt_info":
            digest.update(name + struct.pack("<IQQQ", s[1], s[2], s[3], s[5]))
            if s[1] != 8:
                digest.update(blob[s[4]:s[4] + s[5]])
    digest.update(blob[24:32])
    return digest.hexdigest()


def measure(args):
    start = time.perf_counter_ns()
    p = subprocess.Popen(list(map(str, args)), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    _, status, usage = os.wait4(p.pid, 0)
    wall = time.perf_counter_ns() - start
    p.returncode = os.waitstatus_to_exitcode(status)
    if p.returncode:
        raise RuntimeError(f"measurement exited {p.returncode}: {args}")
    return wall, (usage.ru_utime + usage.ru_stime) * 1e9


def write_csv(name, rows):
    with (RESULTS / name).open("w", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]))
        w.writeheader(); w.writerows(rows)


def select_cpu():
    def snapshot():
        rows = {}
        for line in Path('/proc/stat').read_text().splitlines():
            fields = line.split()
            if fields and fields[0].startswith('cpu') and fields[0][3:].isdigit():
                values = list(map(int, fields[1:9]))
                rows[int(fields[0][3:])] = (sum(values), values[3] + values[4])
        return rows
    before = snapshot(); time.sleep(1); after = snapshot()
    busy = {cpu: 1 - (idle - before[cpu][1]) / max(1, total - before[cpu][0])
            for cpu, (total, idle) in after.items()}
    allowed = sorted(os.sched_getaffinity(0))
    def siblings(cpu):
        path = Path(f'/sys/devices/system/cpu/cpu{cpu}/topology/thread_siblings_list')
        out = []
        for item in (path.read_text().strip() if path.exists() else str(cpu)).split(','):
            ends = list(map(int, item.split('-')))
            out.extend(range(ends[0], ends[-1] + 1))
        return out
    chosen = min(allowed, key=lambda cpu: (max(busy.get(s, 1) for s in siblings(cpu)), busy[cpu], cpu))
    os.sched_setaffinity(0, {chosen})
    return dict(chosen=chosen, allowed_before=allowed, busy_fraction=busy,
                policy='lowest maximum sibling utilization during a one-second pre-run snapshot')


def main():
    RESULTS.mkdir(parents=True, exist_ok=True)
    # A failed rerun must never inherit an old success marker or timing table.
    for filename in ("experiment.exit", "timings.csv", "perf_report.md", "perf_summary.csv"):
        (RESULTS / filename).unlink(missing_ok=True)
    cpu_selection = select_cpu()
    raw = RESULTS / "perf_raw"; raw.mkdir(exist_ok=True)
    events, event_errors = [], {}
    if shutil.which("perf"):
        for e in ["cycles:u", "instructions:u", "branches:u", "branch-misses:u",
                  "L1-icache-load-misses:u", "iTLB-load-misses:u"]:
            p = subprocess.run(["perf", "stat", "-x,", "-e", e, "--", "/bin/true"],
                               capture_output=True, text=True)
            if p.returncode == 0 and "<not supported>" not in p.stderr and "<not counted>" not in p.stderr:
                events.append(e)
            else:
                event_errors[e] = p.stderr
    (RESULTS / "perf_capability.json").write_text(json.dumps(event_errors, indent=2))
    metadata = dict(platform=platform.platform(), repeats=REPEAT, iterations=ITERS,
                    profile_iterations=PROFILE_ITERS, workloads=WORKLOADS, events=events,
                    cuda_visible_devices=os.environ.get("CUDA_VISIBLE_DEVICES"),
                    llvm_bolt=run(["llvm-bolt", "--version"]),
                    cpu_model=next((x for x in Path("/proc/cpuinfo").read_text().splitlines()
                                    if x.startswith("model name")), "unknown"),
                    load_average=os.getloadavg(), affinity=sorted(os.sched_getaffinity(0)),
                    cpu_selection=cpu_selection, order="balanced cyclic order, seed 20261109")
    (RESULTS / "environment.json").write_text(json.dumps(metadata, indent=2))
    (RESULTS / "measurement_mode.csv").write_text(f"{int(bool(events))},{','.join(events)}\n")
    corr, identities, bolt_times, binaries, option_gates = [], [], [], {}, []
    common = ["-reorder-blocks=ext-tsp", "-reorder-functions=cdsort", "-split-functions",
              "-split-all-cold", "-split-eh", "-dyno-stats"]
    for wl in WORKLOADS:
        print(f"[{wl}] profile and variants", flush=True)
        original = ROOT / "bin" / f"bench_{wl}"
        binaries[wl, "baseline"] = original
        profile = RESULTS / f"{wl}.fdata"
        run(["bash", SCRIPTS / "collect_profile.sh", original, profile, PROFILE_ITERS], RESULTS / f"{wl}.profile.log")
        for variant in ["ext_tsp", "single", "refined", "noprofile_off", "noprofile_on"]:
            out = RESULTS / f"{wl}.{variant}"
            args = ["llvm-bolt", original, "-o", out, "-bolt-info=false"]
            args += [f"-data={profile}", *common] if not variant.startswith("noprofile") else ["-reorder-blocks=ext-tsp", "-dyno-stats"]
            if variant in ["single", "refined", "noprofile_on"]:
                args.append("-ext-tsp-refine=true")
            if variant == "single":
                args.append("-ext-tsp-refine-max-chain=1")
            t0 = time.perf_counter()
            run(args, RESULTS / f"{wl}.{variant}.log")
            bolt_times.append(dict(workload=wl, variant=variant, wall_seconds=time.perf_counter() - t0))
            out.chmod(0o755); binaries[wl, variant] = out
        off = hashlib.sha256(binaries[wl, "noprofile_off"].read_bytes()).hexdigest()
        on = hashlib.sha256(binaries[wl, "noprofile_on"].read_bytes()).hexdigest()
        identities.append(f"{wl} noprofile_gate={'PASS' if off == on else 'FAIL'} off={off} on={on}")
        changed = executable_digest(binaries[wl, "ext_tsp"]) != executable_digest(binaries[wl, "refined"])
        identities.append(f"{wl} ext_tsp_vs_refined={'CHANGED' if changed else 'SAME'}")
        single_changed = executable_digest(binaries[wl, "ext_tsp"]) != executable_digest(binaries[wl, "single"])
        identities.append(f"{wl} ext_tsp_vs_single={'CHANGED' if single_changed else 'SAME'}")
        (RESULTS / "layout_identity.txt").write_text("\n".join(identities) + "\n")
        if off != on:
            raise RuntimeError(f"{wl}: no-profile executable sections changed")
        reference_hash = hashlib.sha256(binaries[wl, "ext_tsp"].read_bytes()).hexdigest()
        for label, option in [("negative_gain", "-ext-tsp-refine-min-gain=-0.1"),
                              ("zero_moves", "-ext-tsp-refine-max-moves=0"),
                              ("zero_chain", "-ext-tsp-refine-max-chain=0"),
                              ("excluded_blocks", "-ext-tsp-refine-max-blocks=1")]:
            output = RESULTS / f"{wl}.gate_{label}"
            run(["llvm-bolt", original, "-o", output, "-bolt-info=false",
                 f"-data={profile}", *common, "-ext-tsp-refine=true", option],
                RESULTS / f"{wl}.gate_{label}.log")
            actual_hash = hashlib.sha256(output.read_bytes()).hexdigest()
            option_gates.append(dict(workload=wl, gate=label, sha256=actual_hash,
                                     matches_ext_tsp=int(actual_hash == reference_hash)))
            if actual_hash != reference_hash:
                raise RuntimeError(f"option gate changed the binary: {wl} {label}")
            output.unlink()
        for n in [0, 1, 1000, PROFILE_ITERS, ITERS]:
            expected = run([original, n])
            for variant in [*VARIANTS, "noprofile_off", "noprofile_on"]:
                actual = run([binaries[wl, variant], n])
                corr.append(dict(workload=wl, variant=variant, iterations=n, checksum=actual,
                                 matches_baseline=int(actual == expected)))
                if actual != expected:
                    raise RuntimeError(f"checksum mismatch: {wl} {variant} {n}")
        for variant in VARIANTS:
            measure([binaries[wl, variant], min(ITERS, 4000000)])
    write_csv("correctness.csv", corr); write_csv("bolt_times.csv", bolt_times)
    write_csv("option_gates.csv", option_gates)
    hashes = {str(p.relative_to(ROOT)): hashlib.sha256(p.read_bytes()).hexdigest() for p in binaries.values()}
    (RESULTS / "binary_sha256.json").write_text(json.dumps(hashes, indent=2))
    rng = random.Random(20261109)
    samples = []
    for rep in range(1, REPEAT + 1):
        workloads = list(WORKLOADS); rng.shuffle(workloads)
        for wl in workloads:
            shift = (rep - 1) % len(VARIANTS)
            for variant in VARIANTS[shift:] + VARIANTS[:shift]:
                args = [binaries[wl, variant], ITERS]
                if events:
                    args = ["perf", "stat", "-x,", "-o", raw / f"{wl}__{variant}__{rep}.txt",
                            "-e", ",".join(events), "--", *args]
                wall, cpu = measure(args)
                samples.append(dict(workload=wl, variant=variant, repeat=rep, wall_ns=wall, cpu_ns=cpu))
        print(f"measured repeat {rep}/{REPEAT}", flush=True)
        write_csv("timings.csv", samples)
    run(["python3", SCRIPTS / "summarize.py", RESULTS])
    (RESULTS / "experiment.exit").write_text("0\n")
    print(f"completed: {RESULTS}", flush=True)


if __name__ == "__main__":
    main()
