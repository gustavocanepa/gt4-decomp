/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT ACCEPTED: matches only through constructs that steer the compiler (SET64 do-while macros; dead store to spr->cur; tail statement order found by search). Rewritten naturally it is 607 of 608 instructions off. Not part of the build. */
/* Inferred: sibling of func_004A9470. Builds a GS packet in the scratchpad (0x70002000, cursor at
 * +0x1F8): a 0x130-byte drawing-environment header (like func_004A9ED8's, but with FRAME_1 and
 * FRAME_2 sharing the width word, ZBUF masks and no TEST/FBA quads), then four batches of sprites
 * through func_004A8FB0..func_004A91B8 (three loops of eight 4-sprite tiles, one loop of eight
 * 3-sprite texture flushes), and a tail that closes the packet, fills the DMA tag and the parameter
 * block at start + 0x10 from the scissor rectangle's 64x32 tile coordinates; params[10] is a
 * negative float bit pattern normalised by hand (plzcw) from (fbw - nx - 1) * 32. The tail's statement
 * order was found by search: the stores may alias, and the order also fixes reload's choice of
 * spill registers for the whole function (the header's and loops' reload registers moved with it). */
#include "spr.h"
typedef unsigned int u32;
typedef unsigned long u64;
struct Quad { u32 w0; u32 w4; u64 reg; };
#define SET64(dst, val, addr) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
#define SET64_END(dst, val, addr, end) do { Quad *q = (dst); (end) = (char *)(q + 1); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
typedef unsigned int u128 __attribute__((mode(TI)));

struct Packet {
    int f0;
    u128 *ptr;
    int count;
    int fC;
    int total;
};
struct Spr {
    char pad0[0x1D8];
    u64 flags;
    char pad1E0[0x18];
    char *cur;
};

extern "C" void func_004A8FB0(Packet *, int);
extern "C" void func_004A9020(Packet *);
extern "C" void func_004A9060(Packet *, int);
extern "C" void func_004A90A8(Packet *, int, u64, int);
extern "C" void func_004A90F0(Packet *);
extern "C" int func_004A9108(Packet *, u64, u64);
extern "C" int func_004A9170(Packet *, u64, u64);
extern "C" int func_004A91B8(Packet *);

static inline u64 plzcw(u64 n)
{
    u64 z;
    __asm__("plzcw %0, %1" : "=r"(z) : "r"(n));
    return z;
}

static inline void hdr(u32 fbp1, u32 fbp2, u32 fbw, u64 scissor2)
{
    Spr *s = (Spr *)spr_base();
    u32 *p = (u32 *)s->cur;
    p[0] = 0x10000012;
    p[1] = 0;
    p[2] = 0x06008000;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0x13000000;
    p[7] = 0x51000011;
    SET64((Quad *)(p + 8), 0x1000000000008010ULL, 0xE);
    SET64((Quad *)(p + 12), 0x0FFF00000FFF0000ULL, 0x40);
    SET64((Quad *)(p + 16), scissor2, 0x41);
    u64 w;
    SET64((Quad *)(p + 20), (w = fbw << 16) | (fbp1 & 0x1FF) | 0xFF00000000000000ULL, 0x4C);
    SET64((Quad *)(p + 24), w | (fbp2 & 0x1FF) | 0xFF00000001000000ULL, 0x4D);
    SET64((Quad *)(p + 28), 0x0000800000008000ULL, 0x18);
    SET64((Quad *)(p + 32), 0x3F8000000000ULL, 0x19);
    SET64((Quad *)(p + 36), 0x8000000068ULL, 0x42);
    SET64((Quad *)(p + 40), 1, 0x1A);
    SET64((Quad *)(p + 44), 0, 9);
    SET64((Quad *)(p + 48), 1, 0x14);
    SET64((Quad *)(p + 52), 1, 0x15);
    SET64((Quad *)(p + 56), 0x31002, 0x47);
    SET64((Quad *)(p + 60), 0x31002, 0x48);
    SET64((Quad *)(p + 64), 0x100000000ULL, 0x4E);
    SET64((Quad *)(p + 68), 0x100000000ULL, 0x4F);
    char *end;
    SET64_END((Quad *)(p + 72), 0, 0x49, end);
    s->cur = end;
}

extern "C" void func_004A81A8(u32 a, u32 b, u32 fbw, u32 d, u32 tbp, u32 cbp, u64 scissor, u32 x, u32 y, u32 z)
{
    Packet pkt;
    Spr *spr = (Spr *)spr_base();
    tbp >>= 6;
    a >>= 11;
    d >>= 11;
    cbp >>= 6;
    b >>= 11;
    hdr(d, b, fbw, scissor);
    u32 *start = (u32 *)spr->cur;
    u32 *params = start + 4;
    func_004A8FB0(&pkt, (int)(start + 0x1C));
    u64 tex1 = ((u64)tbp << 37) | 0xA000000580000000UL;
    func_004A9060(&pkt, 0x116);
    int r0 = func_004A9108(&pkt, 6, tex1);
    func_004A9108(&pkt, 1, x);
    func_004A9108(&pkt, 8, 0);
    func_004A90A8(&pkt, 8, 0xFFFFFFFF53D353D3UL, 8);
    long i;
    for (i = 0; i < 8; i++) {
        long col = i & 3; long row = i >> 2; long xy = (row << 24) + (col << 8);
        long uv = i << 8;
        func_004A9170(&pkt, uv, xy + 0x80008000);
        func_004A9170(&pkt, uv + 0x04000080, xy + 0x81008080);
        func_004A9170(&pkt, uv + 0x00100000, xy + 0x80008080);
        func_004A9170(&pkt, uv + 0x04100080, xy + 0x81008100);
    }
    func_004A9060(&pkt, 0x156);
    func_004A9108(&pkt, 1, z);
    func_004A90A8(&pkt, 8, 0xFFFFFFFF53D353D3UL, 8);
    for (i = 0; i < 8; i++) {
        long col = i & 3; long row = i >> 2; long xy = (row << 24) + (col << 8);
        long uv = i << 8;
        func_004A9170(&pkt, uv + 0x80, xy + 0x80008000);
        func_004A9170(&pkt, uv + 0x04000100, xy + 0x81008080);
        func_004A9170(&pkt, uv + 0x00100080, xy + 0x80008080);
        func_004A9170(&pkt, uv + 0x04100100, xy + 0x81008100);
    }
    func_004A9060(&pkt, 0x156);
    func_004A9108(&pkt, 1, y);
    func_004A9108(&pkt, 8, 0x3F73);
    func_004A90A8(&pkt, 8, 0xFFFFFFFF53D353D3UL, 8);
    for (i = 0; i < 8; i++) {
        long col = i & 3; long row = i >> 2; long xy = (row << 24) + (col << 8);
        long uv = i << 8;
        func_004A9170(&pkt, uv + 0x00200040, xy + 0x80008000);
        func_004A9170(&pkt, uv + 0x042000C0, xy + 0x81008080);
        func_004A9170(&pkt, uv + 0x00300040, xy + 0x80008080);
        func_004A9170(&pkt, uv + 0x043000C0, xy + 0x81008100);
    }
    func_004A90A8(&pkt, 6, 0xFFFFFFFFFF53D307UL, 8);
    int r1 = pkt.total;
    for (i = 0; i < 8; i++) {
        long idx = (i & 1) | ((i & 2) << 1) | ((i & 4) >> 1);
        func_004A9170(&pkt, ((((u64)(d << 5) + idx * 4) << 37) | cbp) | 0xA000000D4D304000UL, 0x316);
        func_004A9170(&pkt, 0, 0);
        func_004A9170(&pkt, 0x02000080, 0);
    }
    func_004A90F0(&pkt);
    u32 *end = (u32 *)func_004A91B8(&pkt);
    spr->cur = (char *)end;
    end[0] = 0x150007AA;
    end[1] = 0x11000000;
    end[3] = 0x06000000;
    end[2] = 0;
    spr->cur = (char *)(end + 4);
    int size = (char *)end - (char *)start;
    start[0] = (size / 16) | 0x10000000;
    start[1] = 0;
    start[2] = 0;
    start[3] = ((pkt.total + 6) << 16) | 0x6C00C000;
    u64 y0 = (scissor >> 32) & 0xFFF;
    long Y0 = y0 << 4;
    u64 x0 = scissor & 0xFFF;
    long ty = Y0 >> 9;
    u64 x1 = ((scissor >> 16) & 0xFFF) >> 6;
    long X0 = x0 << 4;
    u64 y1 = ((scissor >> 48) & 0xFFF) >> 5;
    params[1] = pkt.fC + 6;
    params[2] = (pkt.total + 1) / 2;
    long tx = X0 >> 10;
    long xa = X0 & 0xFC00;
    long ya = Y0 & 0xFE00;
    params[18] = ((ya + 0x3F80) << 16) | xa;
    params[22] = ((ya + 0x4180) << 16) | (xa + 0x80);
    long nx = x1 - tx;
    long ny = y1 - ty;
    params[19] = (ya + 0x3780) << 16;
    params[14] = nx;
    params[15] = ny;
    params[23] = (ya + 0x3980) << 16;
    params[3] = (int)(nx & 1) == 0 && !(ny & 1);
    u64 v = (u32)((fbw - (int)nx - 1) << 5);
    long e = (plzcw(v) & 0x1F) - 7;
    params[8] = (((u64)a + tx + ty * 10) << 5) + 0x9D308000;
    params[9] = 0x94000000;
    params[10] = ((0x3A - e) << 23) | ((v << e) & 0x7FFFFF) | (int)0x80000000;
    params[4] = r0;
    params[5] = r1;
    spr->flags |= 0x0000003107FB07FBUL;
}
