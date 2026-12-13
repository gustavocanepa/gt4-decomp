/* NOT MATCHING: 2 of 34 instructions differ. Not part of the build. */
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincos(const float &a, float *s, float *c) { func_0057D8A0(a, s, c); }
struct Vec2 { float v[2]; float &operator[](int i) { return v[i]; } const float &operator[](int i) const { return v[i]; } };

extern "C" void func_00423DD8(Vec2 &out, const Vec2 &in, const float &angle)
{
    float sc[4];
    float a = angle;
    sincos(a, &sc[0], &sc[1]);
    float s = sc[0], c = sc[1];
    float sy = s * in[1];
    out[0] = c * in[0] - sy;
    out[1] = s * in[0] + c * in[1];
}
