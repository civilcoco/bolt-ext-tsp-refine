# -*- coding: utf-8 -*-
"""
Algorithm-level validation for -ext-tsp-refine.

Runs on any machine with a Python 3 interpreter (no LLVM build required).
It builds deterministic synthetic CFGs with profile data that stand for the
workload classes described in the design document, feeds several upstream
layout proxies into the very same refinement that the C++ patch implements,
and scores both layouts with the transliterated LLVM calcExtTspScore().

Outputs:
  results/offline_validation.csv            raw measurements
  results/offline_validation_summary.md    aggregated report

IMPORTANT: this is an *algorithm-level* validation of the objective and of
the no-regression gate. It is NOT a substitute for the end-to-end perf
experiment (docker/run_experiment.sh), which must run on Linux.
"""
import csv
import random
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ext_tsp_score import (Edge, calc_ext_tsp_score, refine_layout, self_test)

HERE = Path(__file__).resolve().parent
RESULTS = HERE / "results"
RESULTS.mkdir(parents=True, exist_ok=True)

MIN_BLOCKS, MAX_BLOCKS = 8, 128
HOT_BLOCKS, MAX_MOVES, MIN_GAIN = 16, 16, 0.001


def make_cfg(kind: str, seed: int = 20261108):
    """Return (sizes, counts, edges) for a representative CFG class."""
    rng = random.Random(seed)
    if kind == "skewed_chain":
        n = 48
        sizes = [rng.randint(8, 40) for _ in range(n)]
        edges = []
        for i in range(n - 1):
            edges.append(Edge(i, i + 1, 1_000_000 - i * 12_000))
            if i % 3 == 0 and i + 7 < n:
                edges.append(Edge(i, i + 7, rng.randint(50, 800)))
        counts = [0] * n
        for e in edges:
            counts[e.src] += e.count
            counts[e.dst] += e.count
        counts[0] = max(counts)
    elif kind == "large_switch":
        n = 64
        sizes = [rng.randint(8, 32) for _ in range(n)]
        edges = []
        for case in range(1, 31):
            hot = 900_000 if case <= 6 else rng.randint(2_000, 30_000)
            edges.append(Edge(0, case, hot))
            edges.append(Edge(case, 0, hot // 2))
        for i in range(31, n - 1):
            edges.append(Edge(i, i + 1, rng.randint(100, 2_000)))
        counts = [0] * n
        for e in edges:
            counts[e.src] += e.count
            counts[e.dst] += e.count
    elif kind == "flat_branches":
        n = 40
        sizes = [16] * n
        edges = []
        for i in range(n - 1):
            edges.append(Edge(i, i + 1, 100_000 + rng.randint(-200, 200)))
            j = rng.randrange(1, n)
            if j != i and j != i + 1:
                edges.append(Edge(i, j, 100_000 + rng.randint(-200, 200)))
        counts = [0] * n
        for e in edges:
            counts[e.src] += e.count
            counts[e.dst] += e.count
    elif kind == "small_function":
        n = 5
        sizes = [16] * n
        edges = [Edge(i, i + 1, 1_000_000 - i * 100_000)
                 for i in range(n - 1)]
        counts = [1_000_000] * n
    elif kind == "no_profile":
        n = 32
        sizes = [rng.randint(8, 40) for _ in range(n)]
        edges = [Edge(i, i + 1, 0) for i in range(n - 1)]
        counts = [0] * n
    elif kind == "oversized_function":
        n = 160
        sizes = [rng.randint(8, 40) for _ in range(n)]
        edges = [Edge(i, i + 1, 900_000 - i * 5_000) for i in range(n - 1)]
        counts = [900_000] * n
    else:
        raise ValueError(kind)
    return sizes, counts, edges


def initial_layouts(n, counts, seed=20261108):
    """Upstream-layout proxies; node 0 (entry) is always pinned first."""
    layouts = {"identity": list(range(n))}
    for tag, s in (("shuffled_a", seed), ("shuffled_b", seed + 1)):
        rest = list(range(1, n))
        random.Random(s).shuffle(rest)
        layouts[tag] = [0] + rest
    layouts["heat_desc"] = [0] + sorted(range(1, n),
                                        key=lambda i: (-counts[i], i))
    # A near-optimal upstream layout: the natural chain order with two
    # adjacent swaps. Represents the common case where ExtTSP already found a
    # good layout and there is little room left for a refinement.
    near = list(range(n))
    for i in (min(3, n - 2), min(9, n - 2)):
        if i + 1 < n:
            near[i], near[i + 1] = near[i + 1], near[i]
    layouts["near_optimal"] = near
    return layouts


def main():
    self_test()
    kinds = ["skewed_chain", "large_switch", "flat_branches",
             "small_function", "no_profile", "oversized_function"]
    rows = []
    for kind in kinds:
        sizes, counts, edges = make_cfg(kind)
        n = len(sizes)
        for tag, layout in initial_layouts(n, counts, seed=20261108 + len(kind)).items():
            t0 = time.perf_counter()
            _, base, final, moves, eligible = refine_layout(
                layout, sizes, counts, edges,
                min_blocks=MIN_BLOCKS, max_blocks=MAX_BLOCKS,
                hot_blocks=HOT_BLOCKS, max_moves=MAX_MOVES,
                min_gain=MIN_GAIN)
            elapsed_ms = (time.perf_counter() - t0) * 1000.0
            rel = (final - base) / max(1.0, abs(base)) * 100.0
            rows.append({
                "workload": kind,
                "blocks": n,
                "edges": len(edges),
                "upstream_layout": tag,
                "eligible": int(eligible),
                "baseline_score": round(base, 4),
                "refined_score": round(final, 4),
                "abs_gain": round(final - base, 4),
                "rel_gain_pct": round(rel, 4),
                "moves_applied": moves,
                "no_regression": int(final >= base - 1e-9),
                "elapsed_ms": round(elapsed_ms, 2),
            })

    csv_path = RESULTS / "offline_validation.csv"
    with csv_path.open("w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
        w.writeheader()
        w.writerows(rows)

    # Aggregated report.
    lines = [
        "# 离线算法验证结果（真实运行输出）",
        "",
        "数据来源：`experiment/run_offline_validation.py`，评分函数为 "
        "`llvm/lib/Transforms/Utils/CodeLayout.cpp` 中 "
        "`codelayout::calcExtTspScore` 的逐行复现；精修算子与 patch 中 "
        "`refineExtTSPLayout()` 同构。固定随机种子 20261108，可重复。",
        "",
        "| 负载类型 | 块数 | 试验数 | 满足条件 | 有提升 | 平均基线分 | "
        "平均精修分 | 平均相对增益 | 最大相对增益 | 平均移动数 | 无回退 |",
        "|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|",
    ]
    for kind in kinds:
        sub = [r for r in rows if r["workload"] == kind]
        gains = [r["rel_gain_pct"] for r in sub]
        improved = [r for r in sub if r["moves_applied"] > 0]
        lines.append(
            "| {kind} | {n} | {cnt} | {elig} | {imp} | {bs:.0f} | {fs:.0f} | "
            "{avg:.3f}% | {mx:.3f}% | {mv:.2f} | {nr}/{cnt} |".format(
                kind=kind, n=sub[0]["blocks"], cnt=len(sub),
                elig=sum(r["eligible"] for r in sub), imp=len(improved),
                bs=sum(r["baseline_score"] for r in sub) / len(sub),
                fs=sum(r["refined_score"] for r in sub) / len(sub),
                avg=sum(gains) / len(gains), mx=max(gains),
                mv=sum(r["moves_applied"] for r in sub) / len(sub),
                nr=sum(r["no_regression"] for r in sub)))
    lines += [
        "",
        "**验收断言**：",
        "",
        "- 全部 {n} 组试验满足 `refined_score >= baseline_score`"
        "（严格接受门，无任何一次回退）：{ok}。".format(
            n=len(rows), ok="通过" if all(r["no_regression"] for r in rows)
            else "失败"),
        "- 三类负对照（`small_function` / `no_profile` / "
        "`oversized_function`）全部为 0 次移动、布局逐字节不变：{ok}。".format(
            ok="通过" if all(r["moves_applied"] == 0 for r in rows
                           if r["workload"] in ("small_function", "no_profile",
                                                "oversized_function"))
            else "失败"),
        "",
        "> 说明 A（代理布局）：这里的 `upstream_layout` 是上游 ExtTSP 输出的"
        "代理（恒等 / 两种固定打乱 / 热度降序 / 近似最优）。本机为 Windows，"
        "无法调用 LLVM 的 `computeExtTspLayout()`，因此该表证明的是「精修算子"
        "在任意输入布局上只提升、不降低主线目标函数」以及「门槛对负对照负载"
        "不改动布局」。相对增益出现数百个百分点，是因为被打乱的初始布局几乎"
        "没有 fall-through，基线分极低；应同时看「平均基线分 / 平均精修分」"
        "的绝对值。`near_optimal` 一列才代表上游已找到好布局的常见情况。",
        "",
        "> 说明 B（目标函数 ≠ 性能）：`flat_branches` 在打乱布局下也有明显的"
        "目标函数增益，但权重均匀时不同布局的实际取指行为差别有限。因此"
        "「目标函数提升」只证明优化按设计工作，不能当作端到端加速比；"
        "真实二进制上的 CPU 时间与墙钟时间见 "
        "`results/perf_report.md`（服务器禁止硬件计数器），不能用本表代替。",
        "",
    ]
    (RESULTS / "offline_validation_summary.md").write_text(
        "\n".join(lines), encoding="utf-8")

    print("wrote", csv_path)
    print("wrote", RESULTS / "offline_validation_summary.md")
    print("rows:", len(rows), "| no-regression:",
          sum(r["no_regression"] for r in rows), "/", len(rows))
    for kind in kinds:
        sub = [r for r in rows if r["workload"] == kind]
        print("  %-20s avg gain %8.3f%%  max %8.3f%%  improved %d/%d"
              % (kind,
                 sum(r["rel_gain_pct"] for r in sub) / len(sub),
                 max(r["rel_gain_pct"] for r in sub),
                 sum(1 for r in sub if r["moves_applied"] > 0), len(sub)))


if __name__ == "__main__":
    main()
