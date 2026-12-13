/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 13 of 256 instructions differ. Not part of the build.
 * Left: rows 64-71 (x block: the q[1].x load and the w[1] / w[3] = 0.4f stores are out of order, and
 * one add.s register differs) and rows 139-146 (y block tail: the w[7]/w[8] stores come after the q[3]
 * load). The y residual is sched1's pending-list flush: it happens at y's w[9] here, and retail's at w[7]
 * needs two more memory references earlier in the block (copying each curve as two block moves does
 * it, but adds address registers). The statement orders were found by a hill-climb over ~2,000 variants. */
/*
 * Per wheel whose flag is set, builds three 14-float Bezier key tracks (x, y, z) through the
 * wheel's four contact points (Car layout as in func_003CA698) and draws them with func_003CA168.
 * Four named curves: each track is filled into the next slot and copied down (retail frame 0x180).
 * Near miss (13 rows): the x block writes w[2] before w[1] and the y block writes w[12]/w[10]
 * before w[7] -- found by a statement-order search; retail instead needs two more memory
 * references than this RTL before the y block's w[7] store in sched1 (haifa pending-list flush).
 */
typedef float f32;
struct Vec3 { f32 x, y, z; };
struct Wheel { Vec3 v[4]; };
struct Car {
    Wheel wheel[4];
    f32 side[4];
    f32 fwd[4];
    int active[4];
};
static inline f32 lerp(f32 a, f32 b, f32 t) { return a * (1.0f - t) + b * t; }
struct Curve {
    int start;
    f32 w[13];
};
extern "C" void func_003CA168(Curve *x, Curve *y, Curve *z, int count);
extern "C" void func_003CAAC8(Car *self)
{
    Curve a, b, c, d;
    for (int i = 0; i < 4; i++) {
        if (self->active[i]) {
            Vec3 *q = self->wheel[i].v;
            b.start = 0;
            b.w[0] = q[0].x;
            b.w[2] = lerp(q[0].x, q[1].x, 0.5f);
            b.w[1] = q[0].x;
            b.w[3] = 0.4f;
            b.w[4] = q[1].x;
            b.w[5] = lerp(q[1].x, q[2].x, 0.333f);
            b.w[6] = lerp(q[1].x, q[2].x, 0.666f);
            b.w[7] = 0.6f;
            b.w[8] = q[2].x;
            b.w[9] = lerp(q[2].x, q[3].x, 0.5f);
            b.w[10] = q[3].x;
            b.w[11] = 1.0f;
            b.w[12] = q[3].x;
            a = b;
            c.start = 0;
            c.w[0] = q[0].y;
            c.w[1] = q[1].y;
            c.w[2] = lerp(q[0].y, q[1].y, 0.9f);
            c.w[3] = 0.4f;
            c.w[4] = q[1].y;
            c.w[5] = lerp(q[1].y, q[2].y, 0.333f);
            c.w[6] = lerp(q[1].y, q[2].y, 0.666f);
            c.w[12] = q[3].y;
            c.w[10] = q[2].y;
            c.w[7] = 0.6f;
            c.w[8] = q[2].y;
            c.w[9] = lerp(q[2].y, q[3].y, 0.1f);
            c.w[11] = 1.0f;
            b = c;
            d.start = 0;
            d.w[0] = q[0].z;
            d.w[1] = q[0].z;
            d.w[2] = lerp(q[0].z, q[1].z, 0.5f);
            d.w[3] = 0.4f;
            d.w[4] = q[1].z;
            d.w[5] = lerp(q[1].z, q[2].z, 0.333f);
            d.w[6] = lerp(q[1].z, q[2].z, 0.666f);
            d.w[7] = 0.6f;
            d.w[8] = q[2].z;
            d.w[9] = lerp(q[2].z, q[3].z, 0.5f);
            d.w[10] = q[3].z;
            d.w[11] = 1.0f;
            d.w[12] = q[3].z;
            c = d;
            func_003CA168(&a, &b, &c, 14);
        }
    }
}
