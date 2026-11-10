# -*- coding: utf-8 -*-
"""Summarize the end-to-end experiment produced by run_experiment.sh.

Reads:
  perf_raw/*<wl>__<variant>__<rep>.txt  (perf stat -x, output)
  wall_times.csv                        (fallback when perf is unavailable)
  correctness.csv, layout_identity.txt, measurement_mode.csv

Writes:
  perf_summary.csv, perf_report.md
"""
import csv
import json
import random
import statistics
import sys
from collections import defaultdict
from pathlib import Path

RESULTS = Path(sys.argv[1] if len(sys.argv) > 1 else "/work/results")
VARIANTS = ["baseline", "ext_tsp", "single", "refined"]
WORKLOADS = ["skewed", "flat", "small"]


def parse_perf_file(path):
    """Return {event: value} from one `perf stat -x,` output."""
    out = {}
    for line in path.read_text(encoding="utf-8", errors="replace").splitlines():
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        parts = line.split(",")
        if len(parts) < 3:
            continue
        value, event = parts[0].strip(), parts[2].strip()
        if not event or value.startswith("<"):
            continue
        try:
            out[event] = float(value)
        except ValueError:
            continue
    return out


def main():
    samples = defaultdict(list)     # (wl, variant, event) -> [values]
    mode = "perf"
    mode_file = RESULTS / "measurement_mode.csv"
    if mode_file.exists():
        first = mode_file.read_text(encoding="utf-8").split(",")[0].strip()
        if first != "1":
            mode = "wall"

    if mode == "perf":
        for f in sorted((RESULTS / "perf_raw").glob("*.txt")):
            stem = f.stem
            parts = stem.split("__")
            if len(parts) != 3:
                continue
            wl, variant, rep = parts
            for event, value in parse_perf_file(f).items():
                samples[(wl, variant, event)].append(value)
    else:
        wf = RESULTS / "wall_times.csv"
        if wf.exists():
            for line in wf.read_text(encoding="utf-8").splitlines():
                p = line.strip().split(",")
                if len(p) == 4:
                    samples[(p[0], p[1], "wall_ns")].append(float(p[3]))

    timing_file = RESULTS / "timings.csv"
    if timing_file.exists():
        for row in csv.DictReader(timing_file.open(encoding="utf-8")):
            for event in ("cpu_ns", "wall_ns"):
                samples[(row["workload"], row["variant"], event)].append(float(row[event]))
    config_file = RESULTS / "environment.json"
    config = json.loads(config_file.read_text()) if config_file.exists() else {}
    variants = ["baseline", "ext_tsp", "single", "refined"] if any(k[1] == "single" for k in samples) else ["baseline", "ext_tsp", "refined"]
    workloads = config.get("workloads", WORKLOADS)
    if timing_file.exists():
        for wl in workloads:
            for variant in variants:
                count = len(samples[wl, variant, "cpu_ns"])
                if count != config.get("repeats", count):
                    raise ValueError(f"Incomplete measurements: {wl} {variant}: {count}")
    events = sorted({k[2] for k in samples})
    if not events:
        events = ["wall_ns"]
    primary = next((e for e in ("cycles:u", "cycles", "cpu_ns", "wall_ns") if e in events), events[0])

    summary = []
    for wl in workloads:
        for event in events:
            base = samples.get((wl, "baseline", event), [])
            base_med = statistics.median(base) if base else None
            for v in variants:
                vals = samples.get((wl, v, event), [])
                if not vals:
                    continue
                med = statistics.median(vals)
                delta = None
                if base_med:
                    delta = (med - base_med) / base_med * 100.0
                summary.append({
                    "workload": wl, "variant": v, "event": event,
                    "samples": len(vals),
                    "median": round(med, 2),
                    "mean": round(statistics.fmean(vals), 2),
                    "stdev": round(statistics.pstdev(vals), 2) if len(vals) > 1 else 0.0,
                    "delta_vs_baseline_pct": ("" if delta is None
                                              else round(delta, 3)),
                })

    with (RESULTS / "perf_summary.csv").open("w", encoding="utf-8",
                                              newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(summary[0].keys()) if summary
                           else ["workload", "variant", "event"])
        w.writeheader()
        w.writerows(summary)

    lines = [
        "# 端到端实验结果",
        "",
        "测量方式：`{}`；主指标：`{}`；重复次数由环境变量 `REPEAT` 控制。".format(
            "perf stat + CPU/wall time" if mode == "perf" else "CPU time + wall time（硬件计数器不可用）",
            primary),
        "",
        "## 主指标中位数与相对 baseline 的变化",
        "",
        "| 负载 | baseline | ext-tsp | single | refined | refined vs baseline | refined vs ext-tsp |",
        "|---|---:|---:|---:|---:|---:|---:|",
    ]
    for wl in workloads:
        get = lambda v: next((r["median"] for r in summary
                              if r["workload"] == wl and r["variant"] == v
                              and r["event"] == primary), None)
        b, e, r = get("baseline"), get("ext_tsp"), get("refined")
        d1 = "" if not (b and r) else "%+.3f%%" % ((r - b) / b * 100.0)
        d2 = "" if not (e and r) else "%+.3f%%" % ((r - e) / e * 100.0)
        lines.append("| {} | {} | {} | {} | {} | {} | {} |".format(
            wl, b, e, get("single"), r, d1, d2))
    lines += ["", "## 验收检查", ""]

    if timing_file.exists():
        timing_rows = list(csv.DictReader(timing_file.open(encoding="utf-8")))
        lines += ["", "配对 CPU 时间变化（每轮 refined/ext-tsp，bootstrap 95% 区间；负数更快）：", ""]
        rng = random.Random(20261109)
        intervals = []
        for wl in workloads:
            by_key = {(r["variant"], r["repeat"]): float(r["cpu_ns"]) for r in timing_rows if r["workload"] == wl}
            ratios = [by_key["refined", rep] / v - 1 for (variant, rep), v in by_key.items() if variant == "ext_tsp"]
            bootstrap = sorted(statistics.median(rng.choices(ratios, k=len(ratios))) * 100 for _ in range(4000))
            estimate = statistics.median(ratios) * 100
            lo, hi = bootstrap[99], bootstrap[3899]
            intervals.append(dict(workload=wl, median_paired_change_pct=estimate, ci95_low=lo, ci95_high=hi))
            lines.append(f"- `{wl}`：{estimate:+.3f}% [{lo:+.3f}%, {hi:+.3f}%]。")
        (RESULTS / "paired_intervals.json").write_text(json.dumps(intervals, indent=2))
        lines.append("- 区间只描述本次运行的样本波动，无法排除共享机器的系统性干扰。")

    corr = RESULTS / "correctness.csv"
    if corr.exists():
        rows = list(csv.DictReader(corr.open(encoding="utf-8")))
        ok = len(rows) == len(workloads) * (len(variants) + 2) * 5 and all(r["matches_baseline"] == "1" for r in rows)
        lines.append("- 功能等价（{} 条运行校验记录，包含各输入的 baseline 记录）：{}".format(
            len(rows), "通过" if ok else "失败"))
    ident = RESULTS / "layout_identity.txt"
    gate_file = RESULTS / "option_gates.csv"
    if gate_file.exists():
        gates = list(csv.DictReader(gate_file.open(encoding="utf-8")))
        passed = sum(r["matches_ext_tsp"] == "1" for r in gates)
        lines.append(f"- C++ 选项回归门（负增益、零移动预算、零链长、块数排除）：{passed}/{len(gates)} 通过。")
    if ident.exists():
        txt = ident.read_text(encoding="utf-8")
        n = txt.count("noprofile_gate=PASS")
        lines.append("- 无 profile 完整 ELF 的 SHA256 一致性（所有变体统一 -bolt-info=false）："
                     "{}/{} 通过".format(n, len(workloads)))
        for line in txt.splitlines():
            lines.append("  - `{}`".format(line))
    lines += [
        "",
        "> 主指标越小越好。CPU 时间不等于 cycles；共享服务器仍存在频率和缓存干扰。"
        "布局没有变化的变体之间出现的时间差应解释为噪声，不是优化收益。"
        "每个负载的是否改动及接受移动数见 layout_identity.txt 与 *.refined.log。",
        "",
    ]
    (RESULTS / "perf_report.md").write_text("\n".join(lines), encoding="utf-8")
    print("wrote", RESULTS / "perf_summary.csv")
    print("wrote", RESULTS / "perf_report.md")
    print("events:", ", ".join(events), "| rows:", len(summary))


if __name__ == "__main__":
    main()
