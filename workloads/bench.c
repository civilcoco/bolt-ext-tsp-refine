/*
 * Test workload for the -ext-tsp-refine course project.
 *
 * MODE 0 : skewed   - a large switch with a heavily skewed hot path (positive case)
 * MODE 1 : flat     - the same CFG, but uniformly distributed inputs (control)
 * MODE 2 : small    - a 3-block function below the refinement threshold
 *
 * The program prints a checksum so that every BOLT variant can be checked for
 * functional equivalence. Build with Makefile (relocations are required by
 * BOLT, see bolt/README.md).
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef MODE
#define MODE 0
#endif

#define ITERS 20000000L

#if MODE == 2

/* Negative control: too few basic blocks to be eligible for refinement. */
__attribute__((noinline)) int hot_dispatch(uint32_t x) {
  volatile int acc = (int)(x & 0xff);
  if (acc & 1)
    acc = acc * 3 + 7;
  else
    acc = acc * 5 - 11;
  return acc;
}

#else

/* 32-way switch: each arm is a distinct basic block. The skewed workload
 * sends ~85% of the calls to case 0/1, so the CFG has a clear hot chain. */
__attribute__((noinline)) int hot_dispatch(uint32_t x) {
  volatile int acc = (int)(x & 0x7f) + 1;
  switch (x & 31u) {
  case 0:  acc = acc * 3 + 1;  acc ^= 0x11; break;
  case 1:  acc = acc * 5 - 2;  acc ^= 0x22; break;
  case 2:  acc = acc + 17;     acc *= 3;    break;
  case 3:  acc = acc - 23;     acc |= 0x33; break;
  case 4:  acc = acc * 7 + 3;  acc ^= 0x44; break;
  case 5:  acc = acc / 3 + 9;  acc <<= 1;   break;
  case 6:  acc = acc ^ 0x55;   acc += 31;   break;
  case 7:  acc = acc * 11 - 4; acc &= 0x1ff; break;
  case 8:  acc = acc + 41;     acc *= 2;    break;
  case 9:  acc = acc - 37;     acc ^= 0x66; break;
  case 10: acc = acc * 13 + 5; acc |= 0x77; break;
  case 11: acc = acc / 5 + 19; acc -= 7;    break;
  case 12: acc = acc ^ 0x88;   acc *= 3;    break;
  case 13: acc = acc + 53;     acc &= 0x3ff; break;
  case 14: acc = acc * 17 - 6; acc ^= 0x99; break;
  case 15: acc = acc / 7 + 29; acc += 13;   break;
  case 16: acc = acc + 61;     acc *= 5;    break;
  case 17: acc = acc - 47;     acc ^= 0xaa; break;
  case 18: acc = acc * 19 + 7; acc |= 0xbb; break;
  case 19: acc = acc / 9 + 31; acc -= 11;   break;
  case 20: acc = acc ^ 0xcc;   acc *= 7;    break;
  case 21: acc = acc + 67;     acc &= 0x7ff; break;
  case 22: acc = acc * 23 - 8; acc ^= 0xdd; break;
  case 23: acc = acc / 11 + 37; acc += 17;  break;
  case 24: acc = acc + 71;     acc *= 11;   break;
  case 25: acc = acc - 59;     acc ^= 0xee; break;
  case 26: acc = acc * 29 + 9; acc |= 0xff; break;
  case 27: acc = acc / 13 + 41; acc -= 19;  break;
  case 28: acc = acc ^ 0x123;  acc *= 13;   break;
  case 29: acc = acc + 73;     acc &= 0xfff; break;
  case 30: acc = acc * 31 - 10; acc ^= 0x456; break;
  default: acc = acc / 17 + 43; acc += 23;  break;
  }
  /* A short hot chain after the switch. */
  if (acc & 1) {
    acc += 11;
    acc ^= 0x5a5a;
  } else {
    acc -= 5;
    acc ^= 0xa5a5;
  }
  return acc;
}

#endif

int main(int argc, char **argv) {
  long iters = ITERS;
  if (argc > 1)
    iters = atol(argv[1]);
  uint32_t seed = 0x12345678u;
  uint64_t sum = 0;
  for (long i = 0; i < iters; ++i) {
    seed = seed * 1664525u + 1013904223u;
    uint32_t x;
#if MODE == 0
    /* ~85% of the calls go to case 0/1 -> strongly skewed profile. */
    x = (seed % 100u < 85u) ? (seed & 1u) : (seed >> 8);
#elif MODE == 1
    /* Uniform distribution -> flat profile (control). */
    x = seed >> 8;
#else
    x = seed >> 8;
#endif
    sum += (uint32_t)hot_dispatch(x);
  }
  printf("checksum %llu\n", (unsigned long long)sum);
  return 0;
}
