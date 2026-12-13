/* compiler: ee-gcc2.96-nsa-nosched1 */
/* Rotates a 2-D vector: out = R(angle) * in, using sin/cos from func_0057D8A0.
 * Built with nsa-nosched1 (first scheduling pass off). With sched1 off, local register allocation follows
 * source order, so c is read before s, s*in[1] is computed first, and references to in[1] and out[1] are
 * bound right after the locals; that gives the original's FP registers. The reference binding was found by
 * search over 54 variants, so the original may have been spelled differently. */
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincos(const float &a, float *s, float *c) { func_0057D8A0(a, s, c); }
struct Vec2 { float v[2]; float &operator[](int i) { return v[i]; } const float &operator[](int i) const { return v[i]; } };

extern "C" void func_00423DD8(Vec2 &out, const Vec2 &in, const float &angle)
{
    float sc[4];
    float a = angle;
    sincos(a, &sc[0], &sc[1]);
    float c = sc[1], s = sc[0];
    const float &y = in[1];
    float &o1 = out[1];
    float sy = s * y;
    out[0] = c * in[0] - sy;
    o1 = s * in[0] + c * y;
}
