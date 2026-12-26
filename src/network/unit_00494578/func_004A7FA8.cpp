/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Uploads a 256-entry CLUT built from three byte tables (r, g, b) and draws with it. The packet
 * holds a GIF tag, the BITBLTBUF/TRXPOS/TRXREG/TRXDIR writes of a 16 x 16 PSMCT24 transfer to
 * buf + 0x800 and an IMAGE tag, followed by the colours as packed RGB bytes, read from the tables in
 * the GS's CLUT order (index bits 3 and 4 swapped). func_004A81A8 then draws with the CLUT, the
 * three given colours and a scissor covering the whole frame buffer, as in func_004A7D90. Returns
 * func_004AA6B8's result for the work buffer. */
#include "spr.h"
typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long u64;

struct Quad { u32 w0; u32 w4; u64 reg; };
/* Stores a GS register write (data, register address) as one quadword. */
#define SET64(dst, val, addr) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
#define SET32(dst, low, high, addr) do { Quad *q = (dst); q->w0 = (low); q->w4 = (high); q->reg = (addr); } while (0)

struct Buf { unsigned short fbp; unsigned char psm; unsigned char pad; int w; int h; };
struct Spr { char p0[0x170]; unsigned short a; unsigned char b; char p173[0x1C0 - 0x173]; long c; char p1c8[0x260 - 0x1C8]; Buf buf; };

extern "C" int func_004AA558(int);
extern "C" void func_0049FE28(void);
extern "C" Quad *func_004ABC90(unsigned int);
extern "C" void func_004A8F78(int);
extern "C" void func_004A81A8(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned long long, unsigned int, unsigned int, unsigned int);
extern "C" int func_004AA6B8(int);

extern "C" int func_004A7FA8(int rgba1, int rgba2, int rgba3, const u8 *r, const u8 *g, const u8 *b)
{
    int buf = func_004AA558(0x1000);
    int clut = buf + 0x800;
    int tex = buf + 0x900;
    func_0049FE28();
    Quad *d = func_004ABC90(0x36);
    SET64(d++, 0x1000000000000004UL, 0xE);
    SET32(d++, 0, (((u32)clut >> 6) & 0x3FFF) | 0x01010000, 0x50);
    SET32(d++, 0, 0, 0x51);
    SET32(d++, 0x10, 0x10, 0x52);
    SET64(d++, 0, 0x53);
    SET64(d++, 0x0800000000008030UL, 0);
    u8 *out = (u8 *)d;
    for (int i = 0; i < 256; i++) {
        int j = (i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
        out[0] = r[j];
        out[1] = g[j];
        out[2] = b[j];
        out += 3;
    }
    func_004A8F78(tex);
    Spr *s = (Spr *)spr_base();
    Buf *fb = &s->buf;
    func_004A81A8((int)(s->c & 0x3fff) << 6, s->a << 11, s->b, buf, clut, tex,
                  ((long)fb->h - 1) << 48 | ((long)fb->w - 1) << 16,
                  rgba1, rgba2, rgba3);
    return func_004AA6B8(buf);
}
