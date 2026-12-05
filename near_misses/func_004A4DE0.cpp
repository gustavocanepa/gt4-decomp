/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 4 of 89 instructions differ. Not part of the build. */
#include "spr.h"
typedef unsigned long long u64;
typedef unsigned int u32;
struct Quad { unsigned int w0; unsigned int w4; u64 reg; };
/* One GS packet entry: 64-bit data, then the register address (A+D format). */
#define SET64(dst, val, addr) do { u64 data = (val); u64 reg = (addr); Quad *q = (dst); q->reg = reg; *(u64 *)q = data; } while (0)
struct Scratch { char pad[0x1F8]; u32 *cur; char pad1FC[0x102C - 0x1FC]; int count; };
extern "C" int func_004A4CF0(u32 *, u32 *, int, int, int, int);
extern "C" void func_004A4DE0(u32 addr, int psm, int width, int a3, int a4, int a5, int a6, u32 src) {
    Scratch *s = (Scratch *)spr_base();
    u32 desc[4];
    desc[0] = ((addr >> 6) & 0xFFFF) | ((((width >> 6)) & 0xFF) << 16) | (psm << 24);
    u32 *p = s->cur;
    int n = func_004A4CF0(p + 4, desc, a3, a4, a5, a6);
    if (n != 0) {
        s->count += n;
        p[0] = 0x10000006;
        p[2] = 0x11000000;
        p[3] = 0x51000006;
        p[1] = 0;
        p += 0x18;
        do {
            int chunk = n < 0x7FF9 ? n : 0x7FF8;
            n -= chunk;
            SET64((Quad *)p, (u64)chunk | (n == 0 ? 0x0800000000008000ULL : 0x8000ULL << 44), 0);
            p += 4;
            p[0] = chunk | 0x30000000;
            p[1] = src & 0x0FFFFFFF;
            p[3] = chunk | 0x51000000;
            src += chunk * 16;
            p[2] = 0;
            p += 4;
            if (n != 0) {
                p[0] = 0x10000001;
                p[1] = 0;
                p[2] = 0;
                p[3] = 0x51000001;
                p += 4;
            }
        } while (n != 0);
        s->cur = p;
    }
}
