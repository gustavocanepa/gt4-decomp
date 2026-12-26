/* Z-axis rotation. Angle matches the one-float class in 00423BF8; the two-slot result is used in 00425AF0.
 * Both x and y are captured before output writes, so in-place rotation preserves the original inputs. */
typedef float f32;
struct Angle {
    f32 a;
    Angle(const f32 &v) : a(v) {}
    Angle(const Angle &o) : a(o.a) {}
};
struct Vec3 { float x, y, z; };
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincosv(const Angle &a, float *s, float *c) { func_0057D8A0(a.a, s, c); }
extern "C" void func_00425770(Vec3 *out, const float *angle, const Vec3 *in)
{
    struct { float s, c; } sc;
    Angle a(*angle);
    sincosv(a, &sc.s, &sc.c);
    float x = in->x, y = in->y;
    float c = sc.c, s = sc.s;
    out->z = in->z;
    float ys = y * s, yc = y * c, xs = x * s, xc = x * c;
    out->y = xs + yc;
    out->x = xc - ys;
}
