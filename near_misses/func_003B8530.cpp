/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
/* NOT A MATCH FOR src/: exact (198 instructions) only while the floats of VuOut are volatile, which has no support
 * beyond the repeated loads. Without that one word 119 of 192 instructions differ. Not part of the build.
 * The original stores each VU0 result as two complete unaligned doublewords and then loads x twice and
 * y twice for the squared length, and each once more later.
 * The first cse pass merges those loads when the local is ordinary. */
#include "vu_macros.h"
typedef unsigned int u32;
typedef unsigned long u64;
typedef float f32;
typedef unsigned int u128 __attribute__((mode(TI)));

/* One VU0/MMI instruction each (config/asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define MMI_PCPYLD(d, hi, lo) __asm__("pcpyld %0, %2, %1" : "=r"(d) : "r"(lo), "0"(hi))
#define VU_QMTC2(v, n) __asm__ volatile("qmtc2.ni %0, $vf" #n : : "r"(v))
#define VU_MULAX(a, b) __asm__ volatile("vmulax.xyzw ACC, $vf" #a ", $vf" #b "x")
#define VU_MADDAY(a, b) __asm__ volatile("vmadday.xyzw ACC, $vf" #a ", $vf" #b "y")
#define VU_MADDAZ(a, b) __asm__ volatile("vmaddaz.xyzw ACC, $vf" #a ", $vf" #b "z")
#define VU_MADDZ(d, a, b) __asm__ volatile("vmaddz.xyzw $vf" #d ", $vf" #a ", $vf" #b "z")
#define VU_MADDW(d, a, b) __asm__ volatile("vmaddw.xyzw $vf" #d ", $vf" #a ", $vf" #b "w")
#define USD(m, v) __asm__ volatile("usd %1, %0" : "=m"(m) : "r"(v))

/* Loads from a 4-byte aligned vector. uld and ulw are assembler pseudo-ops, not single machine instructions:
 * uld becomes an ldl/ldr pair and reads all eight bytes of the operand, ulw an lwl/lwr pair and reads four.
 * With ordinary C loads 39 of 198 instructions differ. */
#define ULD(d, m) __asm__("uld %0, %1" : "=r"(d) : "m"(m))
#define ULW(d, m) __asm__("ulw %0, %1" : "=r"(d) : "m"(m))

/* *(p) = $vfN, as two unaligned doublewords (as in func_003D51B0). */
#define VU_GET_VEC4(n, p) do { u64 _lo, _hi; __asm__ volatile("qmfc2.ni %0, $vf" #n : "=r"(_lo)); __asm__("pcpyud %0, %1, %1" : "=r"(_hi) : "r"(_lo)); USD((p)->d[0], _lo); USD((p)->d[1], _hi); } while (0)

union VuOut { u64 d[2]; volatile float f[4]; };


struct Vec3 { f32 x, y, z; };
struct Vec4 { f32 x, y, z, w; };

struct Flare {
    Vec4 pos;
    char pad10[0x10];
    Vec3 dir;
    char pad2C[4];
    Vec3 at;
    char pad3C[4];
    f32 inner;
    f32 outer;
    Vec3 center;
    char pad54[0xC];
    u32 count;
};

struct FlareEntry {
    Vec3 pos;
    Flare *flare;
    int visible;
    f32 size;
    f32 sx;
    f32 sy;
    f32 depth;
};

struct FlareParams {
    char pad0[0x10];
    f32 radius;
    char pad14[0x14];
    f32 near;
    f32 occlude;
    char pad30[8];
    f32 falloff;
};

struct FlareDrawer {
    char pad0[0xA30];
    int noOcclusion;
    int count;
    FlareEntry entries[100];
    char pad[0x21F0 - 0xA38 - 100 * 0x24];
    FlareParams params;
};

extern "C" int func_003B7C98(FlareDrawer *cam, Vec3 *view, Vec3 *screen, Vec3 *in, f32 radius, f32 near);
extern "C" f32 func_003B8460(FlareDrawer *cam, Vec3 *view, Vec3 *dir, f32 x);
extern "C" int func_003B7EE8(FlareDrawer *cam, Vec3 *screen, f32 a, f32 b);

static inline f32 fabs_(f32 x) { return x < 0.0f ? -x : x; }

static inline int nearly_equal(f32 a, f32 b) { return fabs_(a - b) < 0.01f; }

static inline f32 rsqrt(f32 a, f32 b)
{
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* out = $vf28-30 * in (a direction: no translation). */
static inline void apply_vector(Vec3 *out, Vec3 *in)
{
    u128 v;
    VU_NOP();
    u32 z;
    u64 xy;
    ULD(xy, *(u64 *)&in->x);
    ULW(z, in->z);
    MMI_PCPYLD(v, z, xy);
    VU_QMTC2(v, 1);
    VU_MULAX(28, 1);
    VU_MADDAY(29, 1);
    VU_MADDZ(1, 30, 1);
    VU_GET_VEC3(1, out);
}

/*
 * Queues one lens flare for drawing (at most 100; names inferred). Nothing is queued when the flare's centre
 * is off screen. When the inner and outer sizes differ, the flare's position is transformed by the matrix in
 * $vf28-31 and its x and y, scaled by inner - outer + outer / length, become the entry's scale, and the
 * occlusion fade is skipped; otherwise the scale is 1. The fade comes from the transformed direction and
 * a negative one hides the entry. The view-space position is stored in the entry.
 */
extern "C" void func_003B8530(FlareDrawer *cam, Flare *flare, f32 scale, int occlude)
{
    FlareParams *p;
    FlareEntry *e;
    Vec3 view;
    Vec3 screen;
    f32 r;
    f32 f;

    if (cam->count >= 100)
        return;
    e = &cam->entries[cam->count];
    p = &cam->params;
    r = p->radius;
    if (flare->inner < flare->outer)
        r *= flare->outer;
    else
        r *= flare->inner;
    if (!func_003B7C98(cam, &view, &screen, &flare->center, r, p->near))
        return;
    if (!nearly_equal(flare->inner, flare->outer)) {
        VuOut t;
        occlude = 0;
        {
        u128 v;
        VU_NOP();
        u64 xy, zw;
        ULD(xy, *(u64 *)&flare->pos.x);
        ULD(zw, *(u64 *)&flare->pos.z);
        MMI_PCPYLD(v, zw, xy);
        VU_QMTC2(v, 1);
        VU_MULAX(28, 1);
        VU_MADDAY(29, 1);
        VU_MADDAZ(30, 1);
        VU_MADDW(1, 31, 1);
        VU_GET_VEC4(1, &t);
        }
        f32 len2 = t.f[0] * t.f[0] + t.f[1] * t.f[1];
        if (len2 == 0.0f) {
            e->sx = flare->inner;
            e->sy = 0.0f;
        } else {
            f32 k = flare->inner - flare->outer + rsqrt(flare->outer, len2);
            e->sx = t.f[0] * k;
            e->sy = t.f[1] * k;
        }
    } else {
        e->sx = 1.0f;
        e->sy = 1.0f;
    }
    {
        Vec3 dir;
        apply_vector(&dir, &flare->dir);
        f = -1.0f;
        if (occlude)
            f = func_003B8460(cam, &view, &dir, (f32)flare->count * p->falloff);
        if (f < 0.0f)
            e->visible = 0;
        else if (cam->noOcclusion)
            e->visible = 1;
        else
            e->visible = func_003B7EE8(cam, &screen, 1.0f, p->occlude);
        {
        u128 v;
        VU_NOP();
        u64 xy;
        u32 z;
        ULD(xy, *(u64 *)&flare->at.x);
        ULW(z, flare->at.z);
        MMI_PCPYLD(v, z, xy);
        VU_QMTC2(v, 1);
        VU_MULAX(28, 1);
        VU_MADDAY(29, 1);
        VU_MADDAZ(30, 1);
        VU_MADDW(1, 31, 0);
        VU_GET_VEC3(1, &e->pos);
        }
        e->flare = flare;
        e->size = f * scale;
        e->depth = dir.z * -0.5f;
        cam->count++;
    }
}
