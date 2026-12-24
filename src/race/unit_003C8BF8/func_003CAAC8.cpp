/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * For each of the frame's four rows whose flag is set, builds three key tracks (the x, y and z
 * components) through the row's four points and draws them with func_003CA168. A track is 14
 * floats: Bezier keys at times 0, 0.4, 0.6 and 1, each a time and a value, with the two control
 * values of a segment between its end keys. The x and z tracks ease evenly at both ends; the y
 * track leaves the first point and reaches the last one with its controls at the inner points'
 * heights. The layout is the Frame that func_003D1BE0 passes.
 */
typedef float f32;

struct Vec3 { f32 x, y, z; };

struct Row { Vec3 v[4]; };

struct Frame {
    Row rows[4];      /* 0x00 */
    f32 side[4];      /* 0xC0 */
    f32 fwd[4];       /* 0xD0 */
    int active[4];    /* 0xE0 */
};

static inline f32 lerp(f32 a, f32 b, f32 t) { return a * (1.0f - t) + b * t; }

extern "C" void func_003CA168(f32 *keysX, f32 *keysY, f32 *keysZ, int count);

extern "C" void func_003CAAC8(Frame *self)
{
    for (int i = 0; i < 4; i++) {
        if (self->active[i]) {
            const Vec3 *q = self->rows[i].v;
            f32 keysX[14] = {
                0.0f, q[0].x,
                q[0].x, lerp(q[0].x, q[1].x, 0.5f),
                0.4f, q[1].x,
                lerp(q[1].x, q[2].x, 0.333f), lerp(q[1].x, q[2].x, 0.666f),
                0.6f, q[2].x,
                lerp(q[2].x, q[3].x, 0.5f), q[3].x,
                1.0f, q[3].x,
            };
            f32 keysY[14] = {
                0.0f, q[0].y,
                q[1].y, lerp(q[0].y, q[1].y, 0.9f),
                0.4f, q[1].y,
                lerp(q[1].y, q[2].y, 0.333f), lerp(q[1].y, q[2].y, 0.666f),
                0.6f, q[2].y,
                lerp(q[2].y, q[3].y, 0.1f), q[2].y,
                1.0f, q[3].y,
            };
            f32 keysZ[14] = {
                0.0f, q[0].z,
                q[0].z, lerp(q[0].z, q[1].z, 0.5f),
                0.4f, q[1].z,
                lerp(q[1].z, q[2].z, 0.333f), lerp(q[1].z, q[2].z, 0.666f),
                0.6f, q[2].z,
                lerp(q[2].z, q[3].z, 0.5f), q[3].z,
                1.0f, q[3].z,
            };
            func_003CA168(keysX, keysY, keysZ, 14);
        }
    }
}
