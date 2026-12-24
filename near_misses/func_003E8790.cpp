/* compiler: ee-gcc2.96-nsa-nosib-as2004 */
/* NOT MATCHING: 11 of 262 instructions differ. Not part of the build. Rebuilt 2026-12-21 (the
 * D359 (prototype sweep): func_004A5F00 declared in its matched definition's order (f32 *sinOut, f32 *cosOut, f32 angle); equal count.
 * D191 (ruling): loop 2 uses its own mask local edges (0x33, shifted each step) instead of
 * reusing kind (flags >> 6) for it; the reuse was the rejected reused-unrelated-local pattern and
 * scored 5. Clean count 11.
 * 2026-12-05 draft was lost). asm_vu0-listed: one VU0/MMI instruction per statement.
 * D58 (oracle climb, ruling accepted): e->flags read into a local before MMI_PCPYUD (13 -> 5);
 * left: the lbu issues right after pcpyud here, after the sdl stores in retail.
 * Before D58, left: rows 86-99 only, the schedule of the block between the plane transform and the
 * plane.d < 0 test (retail issues the e->flags load first and stores uv/vert/plane in source
 * order; here the plane.d load goes first). Levers found: goto loops (for/while let loop.c
 * hoist plane.d and strength-reduce the indices: 56), the fallback call placed between loop 2's
 * setup and its body, and the plane test through an inline distance(const Plane *, ...) helper
 * (keeps &plane in $s4 for plane.a as retail does: 14 -> 13).
 *
 * Builds a quad (purpose not confirmed): the four corners around the item (rotated by the entry's angle, scaled
 * by its size), the entry's plane transformed by the current VU0 matrix; when the plane cuts the
 * quad, the clipped parts are built (func_003E8E60/003E8F68) and drawn twice
 * (func_003E8438), otherwise the unclipped fallback (func_003E8728) draws it. */
typedef unsigned char u8;
typedef int s32;
typedef float f32;
typedef unsigned long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

/* One VU0/MMI instruction each (asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define VU_LQC2(n, m) __asm__ volatile("lqc2 $vf" #n ", %0" : : "m"(m))
#define MMI_PCPYLD(d, hi, lo) __asm__("pcpyld %0, %1, %2" : "=r"(d) : "0"(hi), "r"(lo))
#define MMI_PCPYUD(d, s) __asm__("pcpyud %0, %1, %1" : "=r"(d) : "r"(s))
#define VU_QMTC2(v, n) __asm__ volatile("qmtc2.ni %0, $vf" #n : : "r"(v))
#define VU_QMFC2(v, n) __asm__ volatile("qmfc2.ni %0, $vf" #n : "=r"(v))
#define VU_MULAX(a, b) __asm__ volatile("vmulax.xyzw ACC, $vf" #a ", $vf" #b "x")
#define VU_MADDAY(a, b) __asm__ volatile("vmadday.xyzw ACC, $vf" #a ", $vf" #b "y")
#define VU_MADDAZ(a, b) __asm__ volatile("vmaddaz.xyzw ACC, $vf" #a ", $vf" #b "z")
#define VU_MADDW(d, a, b) __asm__ volatile("vmaddw.xyzw $vf" #d ", $vf" #a ", $vf" #b "w")
#define USD(m, v) __asm__ volatile("usd %1, %0" : "=m"(m) : "r"(v))

struct V3 { f32 x, y, z; };
struct V2 { f32 u, v; };
struct Plane { f32 a, b, c, d; };
struct Out { f32 x, y, z, u, v; };
struct Mat44 { u128 m[4]; };
struct Point4 { u64 xy; u64 zw; } __attribute__((packed));

struct Entry {
    char pad0[2];
    u8 flags;
    char pad3;
    s32 color;
    f32 size;
    char padC[8];
    f32 angle;
    char pad18[0x18];
    Point4 plane;
};

struct Item { f32 x, y, z; s32 index; };

struct Self {
    Entry *table;
    char pad4[0x40];
    V2 *uv;
    V3 *vert;
    Plane *plane;
    Mat44 *matrix;
};

extern V2 D_006A3B30[][4];

extern "C" s32 func_003E8BA8(Self *self, Item *item);
extern "C" void func_004A5F00(f32 *sinOut, f32 *cosOut, f32 angle);
extern "C" void func_003E8C70(Self *self, V3 *out, V3 *p);
extern "C" f32 func_003E8CD8(Self *self, Out *out, s32 i);
extern "C" void func_003E8DE0(Self *self, const Out *c, V3 *p, f32 r);
extern "C" s32 func_003E8E60(Self *self, s32 i0, s32 i1, f32 *a, f32 *b, Out *c, Out *d, V3 *v);
extern "C" void func_003E8F68(Self *self, s32 n, f32 *a, f32 *b);
extern "C" void func_003E8438(Self *self, f32 *a, f32 *b, s32 colorA, s32 colorB, s32 n);
extern "C" void func_003E8728(Self *self, V3 *q, s32 color, s32 kind);

static inline f32 distance(const Plane *pl, const f32 *p) { return p[0] * pl->a + p[1] * pl->b + p[2] * pl->c + pl->d; }
extern "C" void func_003E8790(Self *self, Item *item)
{
    V3 q[4];
    f32 s, c;
    Plane pl;
    V3 v[4];
    Out o1, o0;
    f32 a[16], b[12];
    s32 mask, bit, i, i0, i1, m, n, edges;
    f32 t, *p;
    Entry *e = &self->table[item->index];
    s32 color = func_003E8BA8(self, item);
    f32 r2 = e->size + e->size;
    func_004A5F00(&s, &c, e->angle);
    s *= e->size;
    c *= e->size;
    f32 x = item->x, y = item->y, z = item->z;
    q[0].x = x + (c - s); q[0].y = y + (c + s); q[0].z = z;
    q[1].x = x - (c + s); q[1].y = y + (c - s); q[1].z = z;
    q[2].x = x - (c - s); q[2].y = y - (c + s); q[2].z = z;
    q[3].x = x + (c + s); q[3].y = y - (c - s); q[3].z = z;

    u128 w;
    u64 lo, hi;
    VU_NOP();
    u64 pxy = e->plane.xy;
    u64 pzw = e->plane.zw;
    MMI_PCPYLD(w, pzw, pxy);
    VU_QMTC2(w, 1);
    VU_LQC2(20, self->matrix->m[0]);
    VU_LQC2(21, self->matrix->m[1]);
    VU_LQC2(22, self->matrix->m[2]);
    VU_LQC2(23, self->matrix->m[3]);
    VU_MULAX(20, 1);
    VU_MADDAY(21, 1);
    VU_MADDAZ(22, 1);
    VU_MADDW(1, 23, 1);
    VU_QMFC2(lo, 1);
    u8 flags = e->flags;
    MMI_PCPYUD(hi, lo);
    USD(*(u64 *)&pl.a, lo);
    USD(*(u64 *)&pl.c, hi);

    s32 kind = flags >> 6;
    self->uv = D_006A3B30[kind];
    self->vert = q;
    self->plane = &pl;
    if (pl.d < 0.0f) goto fallback;
    mask = 0;
    i = 0;
    bit = 1;
    goto test1;
body1:
    p = &q[0].x + i;
    if (distance(&pl, p) < 0.0f) {
        func_003E8C70(self, (V3 *)(&v[0].x + i), (V3 *)p);
        mask |= bit;
    }
    bit <<= 1;
    i += 3;
test1:
    if (i < 12) goto body1;
    if (mask == 0 || mask == 15) goto fallback;
    i1 = -1;
    i0 = -1;
    mask <<= 4;
    i = 0;
    edges = 0x33;
    bit = 0x10;
    goto test2;
fallback:
    func_003E8728(self, q, color, kind);
    return;
body2:
    m = mask & edges;
    if (m != 0 && m != (edges & 0xF0)) {
        if (m == bit) {
            i0 = i;
            t = func_003E8CD8(self, &o0, i0);
            func_003E8DE0(self, &o0, &v[i0], r2 * t);
        } else {
            i1 = i;
            t = func_003E8CD8(self, &o1, i1);
            func_003E8DE0(self, &o1, &v[i1 + 1], r2 * (1.0f - t));
        }
    }
    i++;
    edges <<= 1;
    bit <<= 1;
test2:
    if (i < 4) goto body2;
    n = func_003E8E60(self, i1, i0, a, b, &o1, &o0, v);
    func_003E8F68(self, n, a, b);
    func_003E8438(self, a, b, color, e->color, n);
    n = func_003E8E60(self, i0, i1, a, b, &o0, &o1, q);
    func_003E8F68(self, n, a, b);
    func_003E8438(self, a, b, color, color, n);
}
