/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (PUT do-while macro; do-while blocks writing the data as two u32 halves; single-use Buf pointer). Rewritten naturally it is 102 of 127 instructions off. Not part of the build. */
/* Uploads a 256-entry CLUT built from three byte tables (r, g, b): entries are read in the GS swizzled order (bits 3
 * and 4 swapped) into the buffer, then a GIF tag and the BITBLTBUF/TRXPOS/TRXREG/TRXDIR A+D writes are queued and
 * func_004A81A8 sends the image. Follows the structure of func_004A7D90; the 0x51/0x52 data words are written as two
 * u32 halves, like the 0x50 one. */
#include "spr.h"
typedef unsigned long u64;
typedef unsigned int u32;
typedef unsigned char u8;

struct AD { u64 data; u64 reg; };
#define PUT(p, d, r) do { AD *q = (p)++; q->data = (d); q->reg = (r); } while (0)

extern "C" int func_004AA558(int);
extern "C" void func_0049FE28(void);
extern "C" AD *func_004ABC90(unsigned int n);
extern "C" void func_004A8F78(int);
extern "C" void func_004A81A8(int, int, int, int, int, int, long, int, int, int);
extern "C" int func_004AA6B8(int);
struct Buf { unsigned short fbp; unsigned char psm; unsigned char pad; int w; int h; };
struct Spr { char p0[0x170]; unsigned short a; unsigned char b; char p173[0x1C0 - 0x173]; long c; char p1c8[0x260 - 0x1C8]; Buf buf; };

extern "C" int func_004A7FA8(int x, int y, int z, const u8 *r, const u8 *g, const u8 *b)
{
    int buf = func_004AA558(0x1000);
    int p = buf + 0x800;
    int q = buf + 0x900;
    func_0049FE28();
    AD *d = func_004ABC90(0x36);
    PUT(d, 0x1000000000000004UL, 0xE);
    do { AD *t = d++; ((u32 *)&t->data)[0] = 0; ((u32 *)&t->data)[1] = (((u32)p >> 6) & 0x3FFF) | 0x01010000; t->reg = 0x50; } while (0);
    do { AD *t = d++; ((u32 *)&t->data)[0] = 0; ((u32 *)&t->data)[1] = 0; t->reg = 0x51; } while (0);
    do { AD *t = d++; ((u32 *)&t->data)[0] = 0x10; ((u32 *)&t->data)[1] = 0x10; t->reg = 0x52; } while (0);
    PUT(d, 0, 0x53);
    PUT(d, 0x0800000000008030UL, 0);
    u8 *out = (u8 *)d;
    for (int i = 0; i < 256; i++) {
        int j = (i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
        out[0] = r[j];
        out[1] = g[j];
        out[2] = b[j];
        out += 3;
    }
    func_004A8F78(q);
    Spr *s = (Spr *)spr_base();
    Buf *fb = &s->buf;
    func_004A81A8((int)(s->c & 0x3fff) << 6, s->a << 11, s->b, buf, p, q,
                  ((long)fb->h - 1) << 48 | ((long)fb->w - 1) << 16,
                  x, y, z);
    return func_004AA6B8(buf);
}
