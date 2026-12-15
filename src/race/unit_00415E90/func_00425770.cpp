struct Vec3 { float x, y, z; };
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincosv(float a, float *s, float *c) { func_0057D8A0(a, s, c); }
extern "C" void func_00425770(Vec3 *out, const float *angle, const Vec3 *in)
{
    struct { float s, c, p[2]; } sc;
    struct { float v, w; } a; a.v = *angle;
    sincosv(a.v, &sc.s, &sc.c);
    float x = in->x, y = in->y;
    float c = sc.c, s = sc.s;
    out->z = in->z;
    float ys = y * s, yc = y * c, xs = x * s, xc = x * c;
    out->y = xs + yc;
    out->x = xc - ys;
}
