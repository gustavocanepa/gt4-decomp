/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Draws a ribbon along a spline: 24 samples of three key tracks (x, y, z), each turned into
 * two parallel line strips pushed apart by 0.01 along two directions perpendicular to the
 * curve. Neighbour 003CA698 (near_misses/) is in the same unit.
 *
 * The three packet pointers are plain locals; global-alloc spills them to 0x30/0x34/0x38,
 * which is where retail reloads strip[0]/strip[1] from. In the second loop the walker p and
 * the byte offset are recomputed from i (loop.c strength-reduces both, which puts their
 * initialisations after the hoisted invariants), and strip[1] + offset is left as a per-pass
 * addu (`off + base` gives retail's operand order).
 */
typedef float f32;

static inline f32 rsqrt_s(f32 one, f32 s)
{
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(one), "f"(s));
    return r;
}

/* 16-byte vector; the reference accessors are what give retail its per-component pointer
   registers (&u.y in $t3, &w.x in $t5, ...), plain member access folds into $sp offsets. */
struct Vec {
    f32 x, y, z, w;
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    f32 &X() { return x; }
    f32 &Y() { return y; }
    f32 &Z() { return z; }
};

struct Vertex {
    f32 x, y, z;
    f32 &X() { return x; }
    f32 &Y() { return y; }
    f32 &Z() { return z; }
};

extern "C" void func_004A1638(int mode);
extern "C" void func_004AB040(int mode);
extern "C" void func_004A2808(int mode, f32 value);
extern "C" void func_004AA1D8(f32 r, f32 g, f32 b, f32 a);
extern "C" void *pglAllocatePacket(int qwords);
/* Declared float-first (same registers under the EE ABI: t in $f12, keys/count in $a0/$a1): the
   argument copies are emitted in prototype order and the first one joins the previous call's
   post-call group in sched1, which gives retail's $f12-before-$a0 on every call. */
extern "C" f32 func_004860E8(f32 t, f32 *keys, int count);
extern "C" void pgluTriangleStrip3fv(int count, f32 *verts, void *uv, unsigned *colors, int a, int b);

extern "C" void func_003CA168(f32 *keysX, f32 *keysY, f32 *keysZ, int count)
{
    Vec u;  /* side direction of strip 0 */
    Vec w;  /* side direction of strip 1: d x u */
    Vec d;  /* direction of the current segment */
    int i;

    func_004A1638(6);
    func_004AB040(15);
    func_004A2808(0x44, 1.0f);
    func_004AA1D8(0.0f, 0.0f, 0.0f, 0.8f);

    f32 *strip0 = (f32 *)pglAllocatePacket(0x24);   /* 48 vertices */
    f32 *strip1 = (f32 *)pglAllocatePacket(0x24);
    unsigned *colors = (unsigned *)pglAllocatePacket(0xC);  /* 48 colours */

    /* Sample the curve at t = 0, 1/23, ..., 1: both strips get each point twice. */
    f32 t = 0.0f;
    f32 *b = strip1;
    f32 *a = strip0;
    unsigned *c = colors;
    for (i = 0; i < 24; i++) {
        if (i == 23) t = 1.0f;
        f32 x = func_004860E8(t, keysX, count);
        f32 y = func_004860E8(t, keysY, count);
        f32 z = func_004860E8(t, keysZ, count);
        t += 1.0f / 23.0f;
        a[0] = x; a[1] = y; a[2] = z;
        a[3] = x; a[4] = y; a[5] = z;
        a += 6;
        b[0] = x; b[1] = y; b[2] = z;
        b[3] = x; b[4] = y; b[5] = z;
        b += 6;
        c[0] = 0x80000000;
        c[1] = 0x80000000;
        c += 2;
    }

    /* Push each pair apart along a frame perpendicular to the segment; the last point keeps
       the previous segment's frame. */
    u.set(1.0f, 0.0f, 0.0f);
    w.set(0.0f, 0.0f, -1.0f);
    for (i = 0; i < 24; i++) {
        if (i < 23) {
            f32 *p = strip0 + i * 6;
            d.X() = p[6] - p[0];
            d.Y() = p[7] - p[1];
            d.Z() = p[8] - p[2];
            f32 len = d.X() * d.X() + d.Y() * d.Y() + d.Z() * d.Z();
            if (len != 0.0f) {
                f32 r = rsqrt_s(1.0f, len);
                d.X() *= r;
                d.Y() *= r;
                d.Z() *= r;
                /* any vector perpendicular to d */
                if (d.X() != 0.0f) {
                    u.X() = -d.Y(); u.Y() = d.X(); u.Z() = 0.0f;
                } else if (d.Y() != 0.0f) {
                    u.X() = 0.0f; u.Y() = -d.Z(); u.Z() = d.Y();
                } else {
                    u.X() = d.Z(); u.Y() = 0.0f; u.Z() = -d.X();
                }
                f32 s = rsqrt_s(1.0f, u.x * u.x + u.y * u.y + u.z * u.z);
                u.x *= s;
                u.y *= s;
                u.z *= s;
                w.X() = d.Y() * u.Z() - d.Z() * u.Y();
                w.y = d.Z() * u.x - d.X() * u.Z();
                w.z = d.X() * u.Y() - d.Y() * u.x;
            }
        }
        f32 *p = strip0 + i * 6;
        int off = i * 24;
        Vertex *bv = (Vertex *)(off + (int)strip1);
        p[0] += u.X() * 0.01f;
        p[1] += u.Y() * 0.01f;
        p[2] += u.Z() * 0.01f;
        p[3] -= u.X() * 0.01f;
        p[4] -= u.Y() * 0.01f;
        p[5] -= u.Z() * 0.01f;
        bv[0].X() += w.X() * 0.01f;
        bv[0].Y() += w.Y() * 0.01f;
        bv[0].Z() += w.Z() * 0.01f;
        bv[1].X() -= w.X() * 0.01f;
        bv[1].Y() -= w.Y() * 0.01f;
        bv[1].Z() -= w.Z() * 0.01f;
    }

    pgluTriangleStrip3fv(0x30, strip0, 0, colors, 0, 0);
    pgluTriangleStrip3fv(0x30, strip1, 0, colors, 0, 0);
    func_004A1638(15);
}
