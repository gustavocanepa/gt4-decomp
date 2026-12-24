/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING under the project rules: the exact bytes come only from the do { } while (0)
 * SET64/SETTAG/SET32 packet macros with block-local temporaries below (the SET64 steering form
 * upstream declined, PR #141). Not part of the build. Removed from src/ on the owner's ruling of
 * 2026-12-20. Natural form (the same stores as static inline functions): 127 of 128 differ
 * (allocation and frame change entirely; match.py check prints 124 of 125 because it cuts the
 * original to the length of a draft that ends in jr $ra). */
/* D198: without the single-use aliases this text carries (char *r for the func_004ABC90 result,
 * Quad *t for the 0x53 register quad), the clean form (static inline SET functions, plain
 * o++ arguments, work/r294/clean_004A7FA8_74.cpp) is 74 of 128. D199 ruling: the 72 found by
 * storing d[0] after d[1]/d[2] (G/B/R order) is a search artifact and is not used. */
#include "spr.h"
/* Uploads a 256-entry CLUT built from three byte tables (red, green, blue; the GS CLUT index
 * swizzle swaps bits 3 and 4) and draws through func_004A81A8, like func_004A7D90. */
typedef unsigned int u32;
typedef unsigned long long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, val, addr) do { u64 data = (val); u64 reg = (addr); Quad *q = (dst); *(u64 *)q = data; q->reg = reg; } while (0)
#define SETTAG(dst, tag, addr) do { u64 reg = (addr); Quad *q = (dst); *(u64 *)q = (tag); q->reg = reg; } while (0)
#define SET32(dst, low, high, addr) do { Quad *q = (dst); q->w0 = (low); q->w4 = (high); q->reg = (addr); } while (0)
extern "C" int func_004AA558(int);
extern "C" void func_0049FE28() throw();
extern "C" char *func_004ABC90(unsigned int n);
extern "C" void func_004A8F78(int);
extern "C" void func_004A81A8(int, int, int, int, int, int, long, int, int, int);
extern "C" int func_004AA6B8(int);
struct Buf { unsigned short fbp; unsigned char psm; unsigned char pad; int w; int h; };
struct Spr { char p0[0x170]; unsigned short a; unsigned char b; char p173[0x1C0 - 0x173]; long c; char p1c8[0x260 - 0x1C8]; Buf buf; };
extern "C" int func_004A7FA8(int x, int y, int z, const unsigned char *red, const unsigned char *green, const unsigned char *blue)
{
    int buf = func_004AA558(0x1000);
    func_0049FE28();
    int p = buf + 0x800;
    int q = buf + 0x900;
    char *r = func_004ABC90(0x36);
    Quad *o = (Quad *)r;
    SET64(o++, 0x1000000000000004ULL, 0xE);
    Quad *t;
    SET32(o++, 0, ((u32)p >> 6 & 0x3FFF) | 0x1010000, 0x50);
    SET32(o++, 0, 0, 0x51);
    SET32(o++, 16, 16, 0x52);
    t = o++;
    SET64(t, 0, 0x53);
    SETTAG(o++, 0x0800000000008030ULL, 0);
    unsigned char *d = (unsigned char *)o;
    for (int i = 0; i < 0x100; i++) {
        int idx = (i & 0xE7) | (i & 8) << 1 | (i & 0x10) >> 1;
        d[0] = red[idx];
        d[1] = green[idx];
        d[2] = blue[idx];
        d += 3;
    }
    func_004A8F78(q);
    Spr *s = (Spr *)spr_base();
    Buf *fb = &s->buf;
    func_004A81A8((int)(s->c & 0x3fff) << 6, s->a << 11, s->b, buf, p, q,
                  ((long)fb->h - 1) << 48 | ((long)fb->w - 1) << 16, x, y, z);
    return func_004AA6B8(buf);
}
