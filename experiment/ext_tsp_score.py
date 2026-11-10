# -*- coding: utf-8 -*-
"""
Offline reference model of the ExtTSP objective and of the refinement
introduced by 0001-bolt-ext-tsp-refine.patch.

The score function below is a direct transliteration of
llvm/lib/Transforms/Utils/CodeLayout.cpp (llvm-project main):

  * double codelayout::calcExtTspScore(Order, NodeSizes, EdgeCounts)
  * static double extTSPScore(...)
  * static double jumpExtTSPScore(...)

The constants are the cl::opt defaults declared in the same file
(lines 68-99 of the snapshot used for this project):

  forward-weight-cond/uncond   = 0.1   forward-distance  = 1024
  backward-weight-cond/uncond  = 0.1   backward-distance = 640
  fallthrough-weight-cond      = 1.0
  fallthrough-weight-uncond    = 1.05

No LLVM binary is needed to run this model, which makes the algorithm-level
experiment reproducible on any machine. End-to-end performance numbers are
produced separately by docker/run_experiment.sh on a Linux host.
"""
from dataclasses import dataclass
from typing import List

FORWARD_WEIGHT = 0.1
BACKWARD_WEIGHT = 0.1
FALLTHROUGH_WEIGHT_COND = 1.0
FALLTHROUGH_WEIGHT_UNCOND = 1.05
FORWARD_DISTANCE = 1024
BACKWARD_DISTANCE = 640


@dataclass(frozen=True)
class Edge:
    src: int
    dst: int
    count: int


def _jump_score(dist: int, max_dist: int, count: int, weight: float) -> float:
    if dist > max_dist:
        return 0.0
    prob = 1.0 - float(dist) / float(max_dist)
    return weight * prob * count


def calc_ext_tsp_score(order: List[int], sizes: List[int],
                       edges: List[Edge]) -> float:
    """Equivalent of codelayout::calcExtTspScore(Order, NodeSizes, EdgeCounts).

    ``order`` is a permutation with order[position] = node index, exactly like
    the value returned by codelayout::computeExtTspLayout().
    """
    n = len(sizes)
    addr = [0] * n
    for idx in range(1, len(order)):
        addr[order[idx]] = addr[order[idx - 1]] + sizes[order[idx - 1]]

    out_degree = [0] * n
    for e in edges:
        out_degree[e.src] += 1

    score = 0.0
    for e in edges:
        src_end = addr[e.src] + sizes[e.src]
        dst = addr[e.dst]
        cond = out_degree[e.src] > 1
        if src_end == dst:
            w = FALLTHROUGH_WEIGHT_COND if cond else FALLTHROUGH_WEIGHT_UNCOND
            score += _jump_score(0, 1, e.count, w)
        elif src_end < dst:
            score += _jump_score(dst - src_end, FORWARD_DISTANCE, e.count,
                                 FORWARD_WEIGHT)
        else:
            score += _jump_score(src_end - dst, BACKWARD_DISTANCE, e.count,
                                 BACKWARD_WEIGHT)
    return score


def refine_layout(layout: List[int], sizes: List[int], counts: List[int],
                  edges: List[Edge], *, min_blocks: int = 8,
                  max_blocks: int = 128, hot_blocks: int = 16,
                  max_moves: int = 16, min_gain: float = 0.001,
                  max_chain: int = 3):
    """Deterministic hill climbing over contiguous-chain insertion moves.

    Mirrors refineExtTSPLayout() in the patch, including the eligibility
    checks, the pinned entry block (node 0 at position 0) and the strict
    score-based acceptance gate. Returns (layout, baseline_score, final_score,
    applied_moves, eligible).
    """
    n = len(layout)
    if n < 3 or not (min_blocks <= n <= max_blocks) or not (min_gain >= 0.0):
        return list(layout), calc_ext_tsp_score(layout, sizes, edges), \
            calc_ext_tsp_score(layout, sizes, edges), 0, False
    if max(counts, default=0) == 0:       # no valid profile
        return list(layout), calc_ext_tsp_score(layout, sizes, edges), \
            calc_ext_tsp_score(layout, sizes, edges), 0, False

    layout = list(layout)
    initial = calc_ext_tsp_score(layout, sizes, edges)
    cur = initial
    candidates = sorted(range(1, n),
                        key=lambda i: (-counts[i], i))[:hot_blocks]
    applied = 0
    for _ in range(max_moves):
        best_score = cur * (1.0 + min_gain)
        best_layout = None
        for node in candidates:
            pos = layout.index(node)
            if pos == 0:                    # entry block is pinned
                continue
            for length in range(1, min(max_chain, n - pos) + 1):
                chain = layout[pos:pos + length]
                for insert in range(1, n - length + 1):
                    if insert == pos:
                        continue
                    trial = layout[:pos] + layout[pos + length:]
                    trial[insert:insert] = chain
                    s = calc_ext_tsp_score(trial, sizes, edges)
                    if s > best_score:
                        best_score = s
                        best_layout = trial
        if best_layout is None:
            break
        layout = best_layout
        cur = best_score
        applied += 1
    return layout, initial, calc_ext_tsp_score(layout, sizes, edges), \
        applied, True


def self_test() -> None:
    """Small hand-checkable invariants of the transliterated objective."""
    sizes = [16, 16, 16]
    # Identity layout: 0 -> 1 is fallthrough, 1 -> 2 is fallthrough.
    e = [Edge(0, 1, 100), Edge(1, 2, 100)]
    assert abs(calc_ext_tsp_score([0, 1, 2], sizes, e) - 210.0) < 1e-9
    # Moving block 2 to the front turns both jumps into short backward jumps.
    assert calc_ext_tsp_score([0, 2, 1], sizes, e) < 210.0
    # A zero-count profile yields a zero objective and no accepted moves.
    _, a, b, m, ok = refine_layout([0, 1, 2], sizes, [0, 0, 0],
                                   [Edge(0, 1, 0), Edge(1, 2, 0)])
    assert a == b == 0.0 and m == 0 and not ok
    print("ext_tsp_score self-test: OK")


if __name__ == "__main__":
    self_test()
