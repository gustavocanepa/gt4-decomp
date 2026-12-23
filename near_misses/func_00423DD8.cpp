/* NOT MATCHING: 10 of 34 instructions differ. Not part of the build. */
/* D103: the angle reaches sincos through the by-value parameter of an inline Rot constructor; the
 * gcc 2.96 inliner turns that parameter into an addressable copy (retail's swc1 $f0, 0x10($sp) and
 * the 0x40 frame), replacing the rejected local copy a = angle (2 of 34 as written, 32 without it).
 * Left: one register choice, a 4-ref product temporary takes $f0 where retail has $f1 (oracle:
 * certified up to allocation, decision distance 1); operand orders and named s/c locals 10-14. */
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincos(const float &a, float *s, float *c) { func_0057D8A0(a, s, c); }
struct Vec2 { float v[2]; float &operator[](int i) { return v[i]; } const float &operator[](int i) const { return v[i]; } };

struct Rot {
    float s, c;
    Rot(float a) { sincos(a, &s, &c); }
};

extern "C" void func_00423DD8(Vec2 &out, const Vec2 &in, const float &angle)
{
    Rot r(angle);
    out[0] = r.c * in[0] - r.s * in[1];
    out[1] = r.s * in[0] + r.c * in[1];
}
