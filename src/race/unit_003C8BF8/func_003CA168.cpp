/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Draws a ribbon along a spline: 24 samples of three key tracks (x, y, z), each turned into
 * two parallel line strips pushed apart by 0.01 along two directions perpendicular to the
 * curve.
 */
typedef float f32;

static inline f32 rsqrt_s(f32 one, f32 s)
{
    f32 r;
    __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(one), "f"(s));
    return r;
}

struct Vec {
    union { f32 values[4]; struct { f32 x, y, z, w; }; };
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    f32 &operator[](int i) { return values[i]; }
};

extern "C" void func_004A1638(int mode);
extern "C" void func_004AB040(int mode);
extern "C" void func_004A2808(int mode, f32 value);
extern "C" void func_004AA1D8(f32 r, f32 g, f32 b, f32 a);
extern "C" void *pglAllocatePacket(int qwords);
/* Evaluates a key track at time t (0..1). */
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
            d[0] = strip0[i * 6 + 6] - strip0[i * 6];
            d[1] = strip0[i * 6 + 7] - strip0[i * 6 + 1];
            d[2] = strip0[i * 6 + 8] - strip0[i * 6 + 2];
            f32 len = d[0] * d[0] + d[1] * d[1] + d[2] * d[2];
            if (len != 0.0f) {
                f32 r = rsqrt_s(1.0f, len);
                d[0] *= r;
                d[1] *= r;
                d[2] *= r;
                /* any vector perpendicular to d */
                if (d[0] != 0.0f) {
                    u[0] = -d[1]; u[1] = d[0]; u[2] = 0.0f;
                } else if (d[1] != 0.0f) {
                    u[0] = 0.0f; u[1] = -d[2]; u[2] = d[1];
                } else {
                    u[0] = d[2]; u[1] = 0.0f; u[2] = -d[0];
                }
                f32 s = rsqrt_s(1.0f, u.x * u.x + u.y * u.y + u.z * u.z);
                u.x *= s;
                u.y *= s;
                u.z *= s;
                w[0] = d[1] * u[2] - d[2] * u[1];
                w.y = d[2] * u.x - d[0] * u[2];
                w.z = d[0] * u[1] - d[1] * u.x;
            }
        }
        strip0[i * 6 + 0] += u[0] * 0.01f;
        strip0[i * 6 + 1] += u[1] * 0.01f;
        strip0[i * 6 + 2] += u[2] * 0.01f;
        strip0[i * 6 + 3] -= u[0] * 0.01f;
        strip0[i * 6 + 4] -= u[1] * 0.01f;
        strip0[i * 6 + 5] -= u[2] * 0.01f;
        strip1[i * 6 + 0] += w[0] * 0.01f;
        strip1[i * 6 + 1] += w[1] * 0.01f;
        strip1[i * 6 + 2] += w[2] * 0.01f;
        strip1[i * 6 + 3] -= w[0] * 0.01f;
        strip1[i * 6 + 4] -= w[1] * 0.01f;
        strip1[i * 6 + 5] -= w[2] * 0.01f;
    }

    pgluTriangleStrip3fv(0x30, strip0, 0, colors, 0, 0);
    pgluTriangleStrip3fv(0x30, strip1, 0, colors, 0, 0);
    func_004A1638(15);
}
