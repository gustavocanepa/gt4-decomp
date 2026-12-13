/* compiler: ee-gcc2.96-nsa-nogcse */
/* NOT MATCHING: 10 of 176 instructions differ. Not part of the build. */
/* CLUT upload: GIF tag, BITBLTBUF/TRXPOS/TRXREG/TRXDIR A+D writes, then an IMAGE tag, with colours scaled and
 * clamped per entry. Remaining: the hoisted 0.0 and 255.0 constants land in f24/f25 the other way round, and the
 * loop head's addiu/mul.s order. Caveat: the do{}while(0) barriers around i++ and the fg call, and the cvt.w.s asm
 * macro, are probably not how the original was written. */
typedef unsigned long u64;
typedef unsigned int u32;
typedef unsigned char u8;

struct AD { u64 data; u64 reg; };
#define PUT(p, d, r) do { AD *q = (p)++; q->data = (d); q->reg = (r); } while (0)

static inline float maxf(float a, float b) { float r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
#define MAX_S(x, z) do { __asm__("max.s %0, %1, %2" : "=f"(x) : "0"(x), "f"(z)); } while (0)
#define MIN_S(x, z) do { __asm__("min.s %0, %1, %2" : "=f"(x) : "0"(x), "f"(z)); } while (0)
#define CVT_W(x) do { __asm__("cvt.w.s %0, %1" : "=f"(x) : "0"(x)); } while (0)
static inline int fbits(float x) { int r; __asm__("mfc1 %0, %1" : "=r"(r) : "f"(x)); return r; }
#define FMIN(dd, a, b) do { __asm__("min.s %0, %1, %2" : "=f"(dd) : "f"(a), "f"(b)); } while (0)
static inline float minf(float a, float b) { float r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }

extern "C" void func_0049FE28(void);
extern "C" AD *func_004ABC90(unsigned int n);
extern "C" float func_004A8AD0(float);
extern "C" float func_004A8BB0(float);

extern "C" void func_004A8CB8(u32 addr, float r, float g, float b, float lo, float hi, float maxv)
{
    func_0049FE28();
    AD *p = func_004ABC90(0x36);
    PUT(p, 0x1000000000000004UL, 0xE);
    do { AD *q = p++; ((u32 *)&q->data)[0] = 0; ((u32 *)&q->data)[1] = ((addr >> 6) & 0x3FFF) | 0x01010000; q->reg = 0x50; } while (0);
    PUT(p, 0, 0x51);
    PUT(p, 0x0000001000000010UL, 0x52);
    PUT(p, 0, 0x53);
    PUT(p, 0x0800000000008030UL, 0);
    u8 *out = (u8 *)p;
    float scale;
    if (lo != hi)
        scale = 1.0f / (hi - lo);
    else
        scale = 0.0f;
    r = 1.0f / maxf(r, 0.0f);
    g = 1.0f / maxf(g, 0.0f);
    b = 1.0f / maxf(b, 0.0f);
    maxv = minf(maxf(maxv, 0.0f), 255.0f);
    int j = 0;
    for (int i = 0; i < 256; ) {
        float t, d;
        int cr, cg, cb;
        t = (float)j * (1.0f / 255.0f);
        cr = 0; cg = 0; cb = 0;
        do { i++; } while (0);
        d = t - lo;
        j = (i & 0xE7) | ((i & 8) << 1) | ((i & 0x10) >> 1);
        if (t > lo) {
            d *= scale;
            float x;
            FMIN(x, d, 1.0f);
            float y = func_004A8AD0(x);
            float fr = r * y;
            float fg = g * y;
            float fb = b * y;
            fr = func_004A8BB0(fr) * 255.0f;
            do { fg = func_004A8BB0(fg) * 255.0f; } while (0);
            fb = func_004A8BB0(fb) * 255.0f;
            MAX_S(fr, 0.0f);
            MAX_S(fg, 0.0f);
            MAX_S(fb, 0.0f);
            MIN_S(fr, maxv);
            MIN_S(fg, maxv);
            MIN_S(fb, maxv);
            CVT_W(fr);
            CVT_W(fg);
            CVT_W(fb);
            cr = fbits(fr);
            cg = fbits(fg);
            cb = fbits(fb);
        }
        out[0] = cr;
        out[1] = cg;
        out[2] = cb;
        out += 3;
    }
}
