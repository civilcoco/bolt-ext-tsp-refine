#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
__attribute__((noinline,noclone)) uint32_t flow_0(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 91u + 82u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b14;
  goto b23;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 628u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b14;
  goto b5;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 9u + 400u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b7;
  goto b16;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 841u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b19;
  goto b22;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 73u + 978u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b21;
  goto b19;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 672u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b15;
  goto b8;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 89u + 640u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b2;
  goto b21;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 95u + 403u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b6;
  goto b17;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 5u + 461u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b5;
  goto b20;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 25u + 107u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b8;
  goto b15;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 3u + 859u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b5;
  goto b12;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 27u + 984u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b20;
  goto b13;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 17u + 51u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b16;
  goto b3;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 19u + 70u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b5;
  goto b4;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 17u + 719u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b9;
  goto b18;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 3u + 305u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b11;
  goto b1;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 55u + 369u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b12;
  goto b6;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 57u + 672u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b22;
  goto b0;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 99u + 841u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b16;
  goto b2;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 35u + 900u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b5;
  goto b9;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 67u + 212u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b15;
  goto b14;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 41u + 979u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b4;
  goto b10;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 23u + 807u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b18;
  goto b7;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 7u + 35u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b6;
  goto b11;
}
__attribute__((noinline,noclone)) uint32_t flow_1(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 71u + 904u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b9;
  goto b1;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 57u + 86u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b6;
  goto b23;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 19u + 822u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b20;
  goto b19;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 13u + 279u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b23;
  goto b17;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 903u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b17;
  goto b13;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 97u + 826u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b18;
  goto b20;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 41u + 140u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b7;
  goto b22;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 29u + 51u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b5;
  goto b2;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 39u + 608u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b5;
  goto b16;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 81u + 322u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b7;
  goto b0;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 59u + 202u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b8;
  goto b11;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 99u + 650u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b2;
  goto b15;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 51u + 886u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b2;
  goto b3;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 91u + 478u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b10;
  goto b7;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 59u + 16u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b17;
  goto b4;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 3u + 818u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b1;
  goto b18;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 43u + 423u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b2;
  goto b12;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 69u + 657u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b5;
  goto b21;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 9u + 44u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b13;
  goto b5;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 61u + 692u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b22;
  goto b6;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 19u + 88u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b7;
  goto b9;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 11u + 898u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b16;
  goto b10;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 981u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b5;
  goto b8;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 77u + 160u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b2;
  goto b14;
}
__attribute__((noinline,noclone)) uint32_t flow_2(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 63u + 503u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b4;
  goto b2;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 91u + 422u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b2;
  goto b16;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 7u + 142u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b16;
  goto b20;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 37u + 461u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b23;
  goto b10;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 969u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b22;
  goto b13;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 37u + 978u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b12;
  goto b11;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 53u + 390u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b2;
  goto b19;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 45u + 905u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b4;
  goto b0;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 85u + 219u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b12;
  goto b14;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 27u + 457u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b14;
  goto b22;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 65u + 424u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b21;
  goto b23;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 89u + 226u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b7;
  goto b8;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 355u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b8;
  goto b18;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 63u + 906u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b10;
  goto b7;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 3u + 683u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b16;
  goto b17;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 77u + 161u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b16;
  goto b4;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 25u + 783u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b14;
  goto b21;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 77u + 828u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b23;
  goto b6;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 17u + 389u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b4;
  goto b9;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 35u + 291u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b6;
  goto b12;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 57u + 60u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b6;
  goto b3;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 99u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b5;
  goto b15;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 829u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b14;
  goto b1;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 5u + 123u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b12;
  goto b5;
}
__attribute__((noinline,noclone)) uint32_t flow_3(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 11u + 345u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b23;
  goto b9;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 55u + 270u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b4;
  goto b15;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 39u + 226u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b12;
  goto b11;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 932u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b19;
  goto b7;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 17u + 570u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b1;
  goto b0;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 620u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b3;
  goto b14;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 61u + 487u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b21;
  goto b1;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 57u + 712u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b11;
  goto b12;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 37u + 666u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b6;
  goto b17;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 73u + 67u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b14;
  goto b21;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 19u + 481u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b13;
  goto b18;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 891u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b9;
  goto b13;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 95u + 177u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b1;
  goto b23;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 729u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b1;
  goto b19;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 11u + 557u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b15;
  goto b4;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 5u + 255u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b22;
  goto b5;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 99u + 317u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b23;
  goto b6;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 47u + 147u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b8;
  goto b20;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 7u + 508u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b5;
  goto b8;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 31u + 981u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b14;
  goto b3;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 85u + 867u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b3;
  goto b2;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 19u + 570u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b6;
  goto b22;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 45u + 431u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b23;
  goto b10;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 75u + 313u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b22;
  goto b16;
}
__attribute__((noinline,noclone)) uint32_t flow_4(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 15u + 294u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b10;
  goto b5;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 5u + 1u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b2;
  goto b21;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 91u + 167u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b17;
  goto b14;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 11u + 486u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b13;
  goto b17;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 526u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b12;
  goto b0;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 51u + 326u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b23;
  goto b10;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 29u + 430u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b10;
  goto b19;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 13u + 887u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b5;
  goto b3;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 99u + 984u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b5;
  goto b13;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 69u + 161u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b2;
  goto b23;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 731u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b13;
  goto b9;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 57u + 836u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b17;
  goto b4;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 97u + 65u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b14;
  goto b7;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 5u + 812u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b9;
  goto b6;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 73u + 662u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b12;
  goto b22;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 3u + 861u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b10;
  goto b18;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 55u + 871u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b18;
  goto b2;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 87u + 139u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b1;
  goto b20;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 29u + 997u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b17;
  goto b8;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 41u + 661u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b15;
  goto b1;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 85u + 559u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b23;
  goto b15;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 3u + 729u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b13;
  goto b16;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 29u + 765u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b12;
  goto b11;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 47u + 810u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b18;
  goto b12;
}
__attribute__((noinline,noclone)) uint32_t flow_5(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 25u + 116u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b5;
  goto b19;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 69u + 183u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b22;
  goto b10;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 89u + 947u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b17;
  goto b21;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 59u + 289u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b20;
  goto b12;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 385u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b7;
  goto b16;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 232u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b12;
  goto b13;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 9u + 154u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b8;
  goto b3;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 63u + 518u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b14;
  goto b2;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 47u + 401u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b17;
  goto b11;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 341u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b11;
  goto b1;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 47u + 621u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b3;
  goto b5;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 69u + 981u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b22;
  goto b20;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 65u + 506u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b5;
  goto b22;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 43u + 505u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b20;
  goto b8;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 91u + 525u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b12;
  goto b9;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 785u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b5;
  goto b18;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 69u + 380u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b14;
  goto b15;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 29u + 623u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b22;
  goto b7;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 65u + 466u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b13;
  goto b17;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 89u + 964u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b22;
  goto b4;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 87u + 29u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b21;
  goto b23;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 43u + 196u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b4;
  goto b14;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 89u + 834u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b20;
  goto b0;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 21u + 928u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b2;
  goto b6;
}
__attribute__((noinline,noclone)) uint32_t flow_6(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 97u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b12;
  goto b9;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 987u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b5;
  goto b18;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 47u + 760u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b13;
  goto b8;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 17u + 242u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b15;
  goto b22;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 17u + 317u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b12;
  goto b13;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 35u + 821u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b22;
  goto b19;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 47u + 668u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b5;
  goto b14;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 5u + 270u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b19;
  goto b12;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 41u + 916u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b1;
  goto b3;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 959u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b20;
  goto b21;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 77u + 672u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b15;
  goto b4;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 43u + 158u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b0;
  goto b5;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 71u + 169u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b13;
  goto b10;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 69u + 382u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b18;
  goto b23;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 67u + 846u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b9;
  goto b20;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 49u + 622u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b11;
  goto b0;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 71u + 586u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b21;
  goto b6;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 87u + 902u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b12;
  goto b7;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 51u + 618u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b12;
  goto b16;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 9u + 423u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b10;
  goto b15;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 25u + 150u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b2;
  goto b11;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 27u + 576u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b6;
  goto b17;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 99u + 424u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b4;
  goto b1;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 57u + 976u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b1;
  goto b2;
}
__attribute__((noinline,noclone)) uint32_t flow_7(uint32_t x, long left) {
  if (left <= 0) return x;
  goto b0;
b0:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 53u + 118u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b2;
  goto b19;
b1:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 77u + 84u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b8;
  goto b17;
b2:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 59u + 215u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b20;
  goto b7;
b3:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 4u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b15;
  goto b5;
b4:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 17u + 941u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b14;
  goto b3;
b5:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 83u + 639u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b16;
  goto b9;
b6:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 39u + 642u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 160u) goto b22;
  goto b13;
b7:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 399u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b3;
  goto b15;
b8:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 99u + 125u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b15;
  goto b21;
b9:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 73u + 914u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b6;
  goto b14;
b10:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 41u + 395u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b5;
  goto b12;
b11:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 97u + 995u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b7;
  goto b22;
b12:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 69u + 237u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b19;
  goto b20;
b13:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 33u + 62u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b0;
  goto b1;
b14:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 11u + 414u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b0;
  goto b8;
b15:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 5u + 192u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b7;
  goto b4;
b16:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 79u + 995u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b13;
  goto b10;
b17:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 43u + 329u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b16;
  goto b2;
b18:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 49u + 651u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 128u) goto b5;
  goto b11;
b19:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 9u + 674u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b6;
  goto b16;
b20:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 77u + 311u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b4;
  goto b23;
b21:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 57u + 741u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 192u) goto b7;
  goto b18;
b22:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 3u + 694u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 96u) goto b18;
  goto b0;
b23:
#ifdef FOOTPRINT
  __asm__ volatile(".rept 32\n.byte 0x0f,0x1f,0x84,0,0,0,0,0\n.endr");
#endif
  x = x * 41u + 8u;
  x ^= x >> 13;
  if (--left == 0) return x;
  if ((x >> 24) < 224u) goto b18;
  goto b6;
}
int main(int argc, char **argv) {
  long n = argc > 1 ? atol(argv[1]) : 40000000;
  uint64_t sum = 0;
#ifdef FOOTPRINT
  for (long done = 0; done < n; done += 2048) {
    long steps = (n - done < 2048 ? n - done : 2048) / 8;
    sum += flow_0(0x12345678u + 0u + (uint32_t)done, steps);
    sum += flow_1(0x12345678u + 1u + (uint32_t)done, steps);
    sum += flow_2(0x12345678u + 2u + (uint32_t)done, steps);
    sum += flow_3(0x12345678u + 3u + (uint32_t)done, steps);
    sum += flow_4(0x12345678u + 4u + (uint32_t)done, steps);
    sum += flow_5(0x12345678u + 5u + (uint32_t)done, steps);
    sum += flow_6(0x12345678u + 6u + (uint32_t)done, steps);
    sum += flow_7(0x12345678u + 7u + (uint32_t)done, steps);
  }
#else
  sum += flow_0(0x12345678u + 0u, n / 8);
  sum += flow_1(0x12345678u + 1u, n / 8);
  sum += flow_2(0x12345678u + 2u, n / 8);
  sum += flow_3(0x12345678u + 3u, n / 8);
  sum += flow_4(0x12345678u + 4u, n / 8);
  sum += flow_5(0x12345678u + 5u, n / 8);
  sum += flow_6(0x12345678u + 6u, n / 8);
  sum += flow_7(0x12345678u + 7u, n / 8);
#endif
  printf("checksum %llu\n", (unsigned long long)sum);
  return 0;
}
