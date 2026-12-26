/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Blends an untextured white sprite over the rectangle at 0x258, split into 64-pixel strips. mode is
 * the low word of the ALPHA_1 value; alpha is scaled by 128 and clamped to the fixed coefficient range 0..255.
 * The A+D writes (DTHE, TEST_1, ALPHA_1, PRIM, RGBAQ, then an XYZ3/XYZ2 pair per strip) go to the
 * packet at c->cur; its DMA/VIF header and GIF tag are written last, when the count is known. The
 * changed registers are then marked dirty. func_004A3620 is the textured version. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned long u64;
static inline float minf(float a, float b) { float r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float maxf(float a, float b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
struct Ctx { char pad[0x1D8]; u64 dirty; char pad1E0[0x18]; int cur; char pad1FC[0x5C]; u16 x, y, x2, y2; };
struct Quad { u32 w0; u32 w4; u64 reg; };
/* Stores a GS register write (data, register address) as one quadword. */
#define SET64(dst, val, addr) do { Quad *q = (dst); u64 data = (val); u64 reg = (addr); *(u64 *)q = data; q->reg = reg; } while (0)
#define AD(reg, val) do { u64 *d = q; q += 2; d[0] = (val); d[1] = (reg); } while (0)
extern "C" void func_004A3498(Ctx *c, u32 mode, float alpha) {
    long a = (int)minf(maxf(alpha * 128.0f, 0.0f), 255.0f);
    u32 *p = (u32 *)c->cur;
    u64 prim = 0x46;
    u64 *q = (u64 *)(p + 8);
    AD(0x45, 0);
    AD(0x47, 0);
    do { u32 *w = (u32 *)q; q += 2; w[0] = mode; w[1] = a; ((u64 *)w)[1] = 0x42; } while (0);
    AD(0, prim);
    do { u32 *w = (u32 *)q; q += 2; w[0] = 0xFFFFFFFF; w[1] = 0x3F800000; ((u64 *)w)[1] = 1; } while (0);
    int n = 5;
    u64 xy = *(u32 *)&c->x;
    u64 xy2 = (c->x + 0x400) | (c->y2 << 16);
    do {
        AD(0xD, xy);
        AD(5, xy2);
        n += 2;
        xy += 0x400;
        xy2 += 0x400;
    } while ((xy & 0xFFFF) < c->x2);
    u32 *h = (u32 *)c->cur;
    if (n + 1) {
        h[0] = (n + 1) | 0x10000000;
        h[1] = 0;
        h[2] = 0x11000000;
        h[3] = (n + 1) | 0x50000000;
        int size = (n + 1) * 16;
        c->cur = c->cur + size + 0x10;
    }
    h += 4;
    SET64((Quad *)h, (u64)(n | 0x8000) | ((u64)1 << 60), 0xE);
    c->dirty |= 0x400000060;
}
