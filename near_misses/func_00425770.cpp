/* NOT MATCHING: 10 of 31 instructions differ. Not part of the build. */
struct Vec3 { float x, y, z; };
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincos(const float &a, float *s, float *c) { func_0057D8A0(a, s, c); }

extern "C" void func_00425770(Vec3 *out, const float *angle, const Vec3 *in)
{
    float sc[4];
    float a = *angle;
    sincos(a, &sc[0], &sc[1]);
    float c = sc[1], s = sc[0];
    float x = in->x, y = in->y;
    out->z = in->z;
    out->y = x * s + y * c;
    out->x = x * c - y * s;

}
