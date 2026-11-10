"""Fixed-seed irregular CFG workload, specified before end-to-end measurements.

The three original switch workloads may already be locally optimal under
ExtTSP. This independent family exercises crossing weighted branches. Eight
fixed seeds are all included; no seed is selected by measured speedup.
"""
from pathlib import Path
import random

lines = ["#include <stdint.h>", "#include <stdio.h>", "#include <stdlib.h>"]
for seed in range(8):
    rng = random.Random(20261109 + seed)
    n = 24
    cycle = list(range(n)); rng.shuffle(cycle)
    # A secondary cycle guarantees reachability; primary edges deliberately
    # compete for destinations instead of forming an easy single hot chain.
    secondary = {cycle[i]: cycle[(i + 1) % n] for i in range(n)}
    hot = {i: rng.choice([j for j in range(n) if j not in (i, secondary[i])]) for i in range(n)}
    lines += [f"__attribute__((noinline,noclone)) uint32_t flow_{seed}(uint32_t x, long left) {{",
              "  if (left <= 0) return x;", "  goto b0;"]
    for node in range(n):
        cold = secondary[node]
        threshold = rng.choice([96, 128, 160, 192, 224])
        lines += [f"b{node}:",
                  "#ifdef FOOTPRINT",
                  '  __asm__ volatile(".rept 32\\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\\n.endr");',
                  "#endif",
                  f"  x = x * {rng.randrange(3, 100, 2)}u + {rng.randrange(1, 1000)}u;",
                  "  x ^= x >> 13;",
                  "  if (--left == 0) return x;",
                  f"  if ((x >> 24) < {threshold}u) goto b{hot[node]};",
                  f"  goto b{cold};"]
    lines += ["}"]
lines += ["int main(int argc, char **argv) {",
          "  long n = argc > 1 ? atol(argv[1]) : 40000000;",
          "  uint64_t sum = 0;",
          "#ifdef FOOTPRINT",
          "  for (long done = 0; done < n; done += 2048) {",
          "    long steps = (n - done < 2048 ? n - done : 2048) / 8;",
          *[f"    sum += flow_{s}(0x12345678u + {s}u + (uint32_t)done, steps);" for s in range(8)],
          "  }",
          "#else",
          *[f"  sum += flow_{s}(0x12345678u + {s}u, n / 8);" for s in range(8)],
          "#endif",
          '  printf("checksum %llu\\n", (unsigned long long)sum);', "  return 0;", "}"]
path = Path(__file__).with_name("branchy.c")
path.write_text("\n".join(lines) + "\n", encoding="utf-8")
print(path)
