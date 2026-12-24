/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 14 of 320 instructions differ. Not part of the build. */
/* D359 (prototype sweep): func_004A2808 takes signed char mode, as its matched definition declares; equal count. */
/* D351 (ruling): func_004860E8 is declared in its real parameter order (keys, count, t). The earlier
 * 12 of 320 declared it float-first (t, keys, count): same registers, but the argument copies follow
 * the prototype order, so that was an unfaithful signature. Retail emits $f12 before $a0 on each
 * spline call; here the $a0/$a1 copies go first (2 rows). */
/*
 * Draws a ribbon along a spline: 24 samples of three key tracks (x, y, z), each turned into
 * two parallel line strips pushed apart by 0.01 along two directions perpendicular to the
 * curve. Neighbour 003CA698 (near_misses/) is in the same unit.
 *
 * Open (all logic, control flow, constants and the stack frame match):
 * - the walker p: retail loads it after w's stores, here before them (writing it after
 *   w.set() instead gives the right load but delays the -1.0f constant: 20 off);
 * - offset loop: retail loads p[4] into $f5 and p[5] into $f4 (swapping the two statements
 *   swaps the stores too), and keeps strip[1] in $v1 with `addu $v0, giv, base`.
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

/* Kept in memory (stack 0x30): strip[1] is reloaded on every pass of the offset loop. */
struct Mesh {
    f32 *strip[2];
    unsigned *colors;
};

extern "C" void func_004A1638(int mode);
extern "C" void func_004AB040(int mode);
extern "C" void func_004A2808(signed char mode, f32 value);
extern "C" void func_004AA1D8(f32 r, f32 g, f32 b, f32 a);
extern "C" void *pglAllocatePacket(int qwords);
/* As in the matched definition (src/engine/unit_0046A050/func_004860E8.cpp) and matched caller
   func_0042DAE0: keys, count, t. */
extern "C" f32 func_004860E8(f32 *keys, int count, f32 t);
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

    Mesh mesh;
    mesh.strip[0] = (f32 *)pglAllocatePacket(0x24);   /* 48 vertices */
    mesh.strip[1] = (f32 *)pglAllocatePacket(0x24);
    mesh.colors = (unsigned *)pglAllocatePacket(0xC);  /* 48 colours */

    /* Sample the curve at t = 0, 1/23, ..., 1: both strips get each point twice. */
    f32 t = 0.0f;
    f32 *b = mesh.strip[1];
    f32 *a = mesh.strip[0];
    unsigned *c = mesh.colors;
    for (i = 0; i < 24; i++) {
        if (i == 23) t = 1.0f;
        f32 x = func_004860E8(keysX, count, t);
        f32 y = func_004860E8(keysY, count, t);
        f32 z = func_004860E8(keysZ, count, t);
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
    f32 *p = mesh.strip[0];
    w.set(0.0f, 0.0f, -1.0f);
    for (i = 0; i < 24; i++) {
        if (i < 23) {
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
        Vertex *bv = (Vertex *)mesh.strip[1] + i * 2;
        p[0] += u.X() * 0.01f;
        p[1] += u.Y() * 0.01f;
        p[2] += u.Z() * 0.01f;
        p[3] -= u.X() * 0.01f;
        p[4] -= u.Y() * 0.01f;
        p[5] -= u.Z() * 0.01f;
        p += 6;
        bv[0].X() += w.X() * 0.01f;
        bv[0].Y() += w.Y() * 0.01f;
        bv[0].Z() += w.Z() * 0.01f;
        bv[1].X() -= w.X() * 0.01f;
        bv[1].Y() -= w.Y() * 0.01f;
        bv[1].Z() -= w.Z() * 0.01f;
    }

    pgluTriangleStrip3fv(0x30, mesh.strip[0], 0, mesh.colors, 0, 0);
    pgluTriangleStrip3fv(0x30, mesh.strip[1], 0, mesh.colors, 0, 0);
    func_004A1638(15);
}
