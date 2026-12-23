/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
/* NOT MATCHING: 7 of 218 instructions differ. Not part of the build. */
/* D92 policy audit: without the volatile float views of the matrices (non-MMIO pinning) (rejected constructs) the draft is 166 of 218 (the rules count that figure). */
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* One VU0/MMI instruction each (asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define MMI_PCPYLD(d, hi, lo) __asm__("pcpyld %0, %1, %2" : "=r"(d) : "0"(hi), "r"(lo))
#define MMI_PCPYUD(d, s) __asm__("pcpyud %0, %1, %1" : "=r"(d) : "r"(s))
#define VU_QMTC2(v, n) __asm__ volatile("qmtc2.ni %0, $vf" #n : : "r"(v))
#define VU_QMFC2(v, n) __asm__ volatile("qmfc2.ni %0, $vf" #n : "=r"(v))
#define VU_MULAX(a, b) __asm__ volatile("vmulax.xyzw ACC, $vf" #a ", $vf" #b "x")
#define VU_MADDAY(a, b) __asm__ volatile("vmadday.xyzw ACC, $vf" #a ", $vf" #b "y")
#define VU_MADDAZ(a, b) __asm__ volatile("vmaddaz.xyzw ACC, $vf" #a ", $vf" #b "z")
#define VU_MADDW(d, a, b) __asm__ volatile("vmaddw.xyzw $vf" #d ", $vf" #a ", $vf" #b "w")
#define USD(m, v) __asm__ volatile("usd %1, %0" : "=m"(m) : "r"(v))

static inline float rsqrt_s(float a, float b) {
    float r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

union VuOut {
    u64 d[2];
    float f[4];
};

struct Point4 { u64 xy; u64 zw; } __attribute__((packed));

struct Light {
    char pad0[0x20];
    Point4 pos;
    float x, y, z;
    char pad3C[4];
    float size;
    char pad44[0x10];
    float r, g, b;
};

struct Owner {
    char pad0[0x240C];
    float r, g, b;
    float maxH, minH, maxW, depth;
};

extern char D_006A2660[];

extern "C" int func_0049C0D8(int a, int b, int c, int d, int e, int f);
extern "C" void func_004A53F8(void);
extern "C" void func_004A5400(void);
extern "C" int pglAllocatePacket(int amount);
extern "C" void func_004A7454(void);
extern "C" void func_004A7844(float x, float y, float z);

extern "C" void func_003B8EA0(Owner *self, Light *l, float alpha) {
    union VuOut m, n, t;
#define M(i) (((volatile float *)m.f)[i])
#define T(i) (((volatile float *)t.f)[i])
#define N(i) (((volatile float *)n.f)[i])
    u64 lo, hi, pxy, pzw;
    u128 v;
    float z, s, mz;

    func_004A53F8();
    func_004A7844(l->x, l->y, l->z);
    VU_NOP();
    VU_QMFC2(lo, 31);
    MMI_PCPYUD(hi, lo);
    USD(m.d[0], lo);
    USD(m.d[1], hi);
    VU_QMFC2(lo, 29);
    MMI_PCPYUD(hi, lo);
    USD(n.d[0], lo);
    USD(n.d[1], hi);
    z = m.f[2] + 0.5f;
    if (z > 0.0f) goto out;
    pxy = l->pos.xy;
    pzw = l->pos.zw;
    MMI_PCPYLD(v, pzw, pxy);
    VU_QMTC2(v, 1);
    VU_MULAX(28, 1);
    VU_MADDAY(29, 1);
    VU_MADDAZ(30, 1);
    VU_MADDW(1, 31, 1);
    VU_QMFC2(lo, 1);
    MMI_PCPYUD(hi, lo);
    USD(t.d[0], lo);
    USD(t.d[1], hi);
    s = rsqrt_s(T(0) * M(0) + T(1) * M(1) + T(2) * M(2),
                M(0) * M(0) + M(1) * M(1) + M(2) * M(2));
    if (s < 0.0f) {
    out:
        func_004A5400();
        return;
    }
    {
        alpha *= s;
        float k = z / M(2);
        float cx = M(0) * k;
        float cy = M(1) * k;
        float *vtx = (float *)pglAllocatePacket(3);
        int *col = (int *)pglAllocatePacket(1);
        func_004A7454();
        float h = (self->maxH - self->minH) * s + self->minH;
        h *= l->size;
        float w = self->maxW;
        float d = self->depth;
        if (l->y < w) w = l->y;
        float c = N(0);
        float sn = -N(1);
        vtx[2] = z;
        vtx[5] = z;
        vtx[8] = z;
        vtx[11] = z;
        vtx[0] = cx + (h * sn - -w * c);
        vtx[1] = cy + (h * c + -w * sn);
        vtx[3] = cx + (-h * sn - -w * c);
        vtx[4] = cy + (-h * c + -w * sn);
        vtx[6] = cx + (h * sn - -d * c);
        vtx[7] = cy + (h * c + -d * sn);
        vtx[9] = cx + (-h * sn - -d * c);
        vtx[10] = cy + (-h * c + -d * sn);
        float r = l->r * alpha * self->r;
        float g = l->g * alpha * self->g;
        float b = l->b * alpha * self->b;
        if (r > 255.0f) r = 255.0f;
        if (g > 255.0f) g = 255.0f;
        if (b > 255.0f) b = 255.0f;
        int rgb = (int)r | ((int)g << 8) | ((int)b << 16);
        col[3] = rgb;
        col[2] = rgb;
        col[1] = rgb;
        col[0] = rgb;
        func_0049C0D8(4, (int)vtx, (int)D_006A2660, (int)col, 0, 0);
        func_004A5400();
    }
}
