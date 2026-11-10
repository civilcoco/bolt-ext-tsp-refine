# -*- coding: utf-8 -*-
"""Edge-case stress tests for the -ext-tsp-refine algorithm (Python model).

The model is line-for-line isomorphic to refineExtTSPLayout() in the patch, so
these tests check the *logic* that the C++ code implements: permutation
validity, entry-block pinning, strict no-regression, eligibility thresholds,
option extremes and determinism.
"""
import random
import sys
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from ext_tsp_score import Edge, calc_ext_tsp_score, refine_layout

FAILURES = []


def check(name, cond, detail=""):
    status = "PASS" if cond else "FAIL"
    if not cond:
        FAILURES.append(f"{name}: {detail}")
    print(f"  [{status}] {name}" + (f"  {detail}" if detail and not cond else ""))


def make_case(n, seed=7, skew=True):
    rng = random.Random(seed)
    sizes = [rng.randint(4, 48) for _ in range(n)]
    edges = []
    for i in range(n - 1):
        c = (n - i) * 100000 if skew else 100000
        edges.append(Edge(i, i + 1, c))
        if i + 3 < n:
            edges.append(Edge(i, i + 3, c // 20 if skew else 100000))
    counts = [0] * n
    for e in edges:
        counts[e.src] += e.count
        counts[e.dst] += e.count
    order = list(range(n))
    rng.shuffle(order[1:])          # shuffle in place is fine, entry stays 0
    rest = order[1:]
    rng.shuffle(rest)
    order = [0] + rest
    return sizes, counts, edges, order


print("== 1. permutation validity / entry pinning / no-regression ==")
for n in (8, 9, 16, 33, 64, 128):
    sizes, counts, edges, order = make_case(n)
    layout, base, final, moves, ok = refine_layout(order, sizes, counts, edges)
    check(f"n={n} permutation intact", sorted(layout) == list(range(n)))
    check(f"n={n} entry pinned", layout[0] == 0)
    check(f"n={n} no regression", final >= base - 1e-9,
          f"base={base} final={final}")
    check(f"n={n} eligible", ok)

print("== 2. eligibility thresholds ==")
for n, expect in ((3, False), (7, False), (8, True), (128, True), (129, False)):
    sizes, counts, edges, order = make_case(n)
    _, b, f, m, ok = refine_layout(order, sizes, counts, edges)
    check(f"n={n} eligible={expect}", ok == expect and (expect or m == 0),
          f"ok={ok} moves={m}")

print("== 3. option extremes ==")
sizes, counts, edges, order = make_case(32)
for kw, expect_zero in (
        (dict(hot_blocks=0), True),
        (dict(max_moves=0), True),
        (dict(max_chain=0), True),
        (dict(min_gain=1e9), True),
        (dict(min_gain=-0.1), True),
        (dict(min_gain=float('nan')), True),
        (dict(min_gain=float('inf')), True),
        (dict(min_gain=0.0), False),
        (dict(hot_blocks=1), False),
        (dict(max_blocks=8), True)):
    _, b, f, m, ok = refine_layout(order, sizes, counts, edges, **kw)
    if kw.get("max_blocks") == 8:
        check("max_blocks=8 excludes n=32", not ok and m == 0)
    else:
        check(f"{kw} -> zero_moves={expect_zero}", (m == 0) == expect_zero,
              f"moves={m} ok={ok}")
    check(f"{kw} no regression", f >= b - 1e-9)

print("== 4. degenerate profiles / CFG shapes ==")
# zero profile
sizes, _, edges, order = make_case(16)
_, b, f, m, ok = refine_layout(order, sizes, [0] * 16, edges)
check("zero profile untouched", m == 0 and not ok and b == f)
# uniform counts
sizes, counts, edges, order = make_case(24, skew=False)
lay, b, f, m, ok = refine_layout(order, sizes, counts, edges)
check("uniform counts valid permutation", sorted(lay) == list(range(24)))
check("uniform counts no regression", f >= b - 1e-9)
# self loops only + no out-degree
sizes = [16] * 10
edges = [Edge(i, i, 1000) for i in range(10)]
lay, b, f, m, ok = refine_layout(list(range(10)), sizes, [1000] * 10, edges)
check("self-loop only: valid + no regression",
      sorted(lay) == list(range(10)) and f >= b - 1e-9)
# single block
lay, b, f, m, ok = refine_layout([0], [16], [1], [])
check("n=1 no crash, ineligible", lay == [0] and m == 0 and not ok)
# empty edge list
lay, b, f, m, ok = refine_layout(list(range(12)), [16] * 12, [1] * 12, [])
check("no edges: score 0, no move accepted", b == 0.0 and f == 0.0 and m == 0)

print("== 5. determinism ==")
sizes, counts, edges, order = make_case(48, seed=99)
original_order = list(order)
r1 = refine_layout(order, sizes, counts, edges)
r2 = refine_layout(order, sizes, counts, edges)
check("same input -> same output", r1 == r2)
r3 = refine_layout(list(order), sizes, counts, edges)
check("input list not mutated", order == original_order)

print("== 6. entry block is the hottest node ==")
sizes = [16] * 20
counts = [10**9] + [1] * 19
edges = [Edge(0, i, 1000) for i in range(1, 20)] + [Edge(i, 0, 1000) for i in range(1, 20)]
order = list(range(20))
lay, b, f, m, ok = refine_layout(order, sizes, counts, edges)
check("hottest entry still pinned at 0", lay[0] == 0)
check("valid permutation", sorted(lay) == list(range(20)))

print("== 7. worst-case runtime budget (n=128, 16 candidates, 16 moves) ==")
sizes, counts, edges, order = make_case(128, seed=3)
t0 = time.perf_counter()
lay, b, f, m, ok = refine_layout(order, sizes, counts, edges)
dt = (time.perf_counter() - t0) * 1000
check("n=128 completes", sorted(lay) == list(range(128)))
print(f"     n=128 refined in {dt:.1f} ms, moves={m}, gain={(f-b)/max(1,b)*100:.3f}%")

print("== 8. chain move escapes a single-insertion local optimum ==")
sizes = [15, 31, 49, 31, 45, 23, 35, 58]
edges = [Edge(a, b, c) for a, b, c in [
    (0, 3, 487), (0, 6, 828), (1, 2, 541), (1, 4, 242),
    (2, 0, 380), (2, 7, 956), (3, 6, 149), (3, 0, 813),
    (4, 3, 711), (4, 1, 44), (5, 6, 790), (6, 4, 453),
    (7, 0, 554), (7, 2, 510)]]
counts = [sum(e.count for e in edges if e.src == i or e.dst == i) for i in range(8)]
single = refine_layout(list(range(8)), sizes, counts, edges, max_chain=1, min_gain=0)
again = refine_layout(single[0], sizes, counts, edges, max_chain=1, min_gain=0)
chain = refine_layout(single[0], sizes, counts, edges, max_chain=3, min_gain=0)
check("single insertion is at a local optimum", again[3] == 0)
check("chain insertion improves that optimum", chain[2] > single[2] and chain[3] > 0)
check("chain preserves entry and permutation", chain[0][0] == 0 and sorted(chain[0]) == list(range(8)))
wide = refine_layout(single[0], sizes, counts, edges, max_chain=2**32-1, min_gain=0)
check("oversized chain bound is clamped", wide[0][0] == 0 and sorted(wide[0]) == list(range(8)) and wide[2] >= single[2])

print()
if FAILURES:
    print("FAILURES:")
    for f in FAILURES:
        print(" -", f)
    sys.exit(1)
print("ALL EDGE-CASE TESTS PASSED")
