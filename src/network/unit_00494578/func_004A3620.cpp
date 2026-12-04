/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned long u64;
static inline float minf(float a, float b) { float r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static inline float maxf(float a, float b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
struct Ctx { char pad[0x1D8]; u64 dirty; char pad1E0[0x18]; u32 *cur; };
struct Rect { u32 p0; u32 w; u32 h; u16 x, y, x2, y2; };
struct Tex { u16 tbp; u8 tbw; u8 psm; u32 w; u32 h; };
#define AD(reg, val) do { u64 *d = q; q += 2; d[0] = (val); d[1] = (reg); } while (0)
extern "C" void func_004A3620(Ctx *c, Rect *r, Tex *t, u32 mode, int dy, int dv, float alpha) {
    long a = (int)minf(maxf(alpha * 128.0f, 0.0f), 255.0f);
    u32 *p = c->cur;
    u64 prim = 0x156;
    u64 *tag = (u64 *)(p + 4);
    u64 *q = tag + 2;
    AD(0x3F, 0);
    AD(0x45, 0);
    AD(0x47, 0);
    do { u32 *w = (u32 *)q; q += 2; w[0] = mode; w[1] = a; ((u64 *)w)[1] = 0x42; } while (0);
    AD(0x14, 1);
    AD(6, (u64)t->tbp | ((u64)t->tbw << 14) | ((u64)t->psm << 20) | ((u64)10 << 26) | ((u64)10 << 30) | ((u64)1 << 34));
    AD(8, 0);
    AD(0, prim);
    do { u32 *w = (u32 *)q; q += 2; w[0] = 0x80808080; w[1] = 0x3F800000; ((u64 *)w)[1] = 1; } while (0);
    u32 x = r->x;
    u32 y = r->y;
    u32 x2 = x + 0x400;
    u32 y2 = r->y2;
    u32 v1 = (y2 - y) * t->h / r->h + dv;
    do {
        u32 u0 = (x - r->x) * t->w / r->w;
        u32 u1 = (x2 - r->x) * t->w / r->w;
        AD(3, (u32)((dv << 16) | u0));
        AD(0xD, (u32)(((y + dy) << 16) | x));
        AD(3, (u32)((v1 << 16) | u1));
        AD(5, (u32)(((y2 + dy) << 16) | x2));
        x += 0x400;
        x2 += 0x400;
    } while (x < r->x2);
    int n = (u32)((char *)q - (char *)tag) >> 4;
    u32 *h = c->cur;
    if (n) {
        h[0] = n | 0x10000000;
        h[1] = 0;
        h[2] = 0x11000000;
        h[3] = n | 0x50000000;
        c->cur += n * 4 + 4;
    }
    tag[0] = (u64)((n - 1) | 0x8000) | ((u64)1 << 60);
    tag[1] = 0xE;
    do { c->dirty |= 0x4000006E0; } while (0);
}
