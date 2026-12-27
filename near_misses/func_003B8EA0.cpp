/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
/* NOT A MATCH FOR src/: exact (218 instructions) only while the floats of VuOut are volatile, which has no support
 * beyond the repeated loads. Without that one word 154 of 206 instructions differ. Not part of the build.
 * The original stores each VU0 result as two complete unaligned doublewords and then loads the eye vector's
 * x, y and z three times each in one block.
 * The first cse pass merges those loads when the local is ordinary. */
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

/* (buf) = $vfN, stored as two unaligned doublewords (the read macro of func_003D51B0). */
#define VU_READ(n, buf) do { u64 _lo, _hi; VU_QMFC2(_lo, n); MMI_PCPYUD(_hi, _lo); USD((buf).d[0], _lo); USD((buf).d[1], _hi); } while (0)
/* $vfN = (p), loaded as two unaligned doublewords. */
#define VU_LOAD(n, p) do { u128 _v; u64 _xy = (p).xy; u64 _zw = (p).zw; MMI_PCPYLD(_v, _zw, _xy); VU_QMTC2(_v, n); } while (0)

/* Four floats read back from a VU0 register. */
union VuOut { u64 d[2]; volatile float f[4]; };


struct Point4 { u64 xy; u64 zw; } __attribute__((packed));

struct Light {
    char pad0[0x20];
    Point4 dir;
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

/*
 * Draws one car light as a flat coloured quad facing the viewer. Nothing is drawn when the light is not at
 * least half a unit in front of the eye, or when its transformed direction points against the line from the
 * eye to the light. The projection of that direction on the line scales the colour (together with alpha) and
 * sets the half length between the owner's minimum and maximum, times the light's size. Across, the quad runs
 * from maxW, limited to the light's own y, to depth; it is turned to follow the light's y axis on screen. The
 * centre is moved half a unit towards the eye along the line of sight. Each colour channel is the light's
 * times the owner's, limited to 255.
 */
extern "C" void func_003B8EA0(Owner *self, Light *l, float alpha) {
    VuOut eye, axis;

    func_004A53F8();
    func_004A7844(l->x, l->y, l->z);
    VU_NOP();
    VU_READ(31, eye);
    VU_READ(29, axis);
    float z = eye.f[2] + 0.5f;
    if (z > 0.0f) {
        func_004A5400();
        return;
    }
    VU_LOAD(1, l->dir);
    VU_MULAX(28, 1);
    VU_MADDAY(29, 1);
    VU_MADDAZ(30, 1);
    VU_MADDW(1, 31, 1);
    VuOut facing;
    VU_READ(1, facing);
    float s = rsqrt_s(facing.f[0] * eye.f[0] + facing.f[1] * eye.f[1] + facing.f[2] * eye.f[2],
                      eye.f[0] * eye.f[0] + eye.f[1] * eye.f[1] + eye.f[2] * eye.f[2]);
    if (s < 0.0f) {
        func_004A5400();
        return;
    }
    alpha *= s;
    float k = z / eye.f[2];
    float cx = eye.f[0] * k;
    float cy = eye.f[1] * k;
    float *vtx = (float *)pglAllocatePacket(3);
    int *col = (int *)pglAllocatePacket(1);
    func_004A7454();
    float h = (self->maxH - self->minH) * s + self->minH;
    h *= l->size;
    float w = self->maxW;
    float d = self->depth;
    if (l->y < w) w = l->y;
    float c = axis.f[0];
    float sn = -axis.f[1];
    vtx[11] = vtx[8] = vtx[5] = vtx[2] = z;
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
    col[0] = col[1] = col[2] = col[3] = rgb;
    func_0049C0D8(4, (int)vtx, (int)D_006A2660, (int)col, 0, 0);
    func_004A5400();
}
