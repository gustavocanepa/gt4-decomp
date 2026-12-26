/* compiler: ee-gcc2.96-nsa-nosched1 */
// Two-component rotation. The adjacent 00425AF0 uses the same two-slot sine/cosine result.
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincos(const float &a, float *s, float *c) { func_0057D8A0(a, s, c); }
struct Vec2 { float v[2]; float &operator[](int i) { return v[i]; } const float &operator[](int i) const { return v[i]; } };

extern "C" void func_00423DD8(Vec2 &out, const Vec2 &in, const float &angle)
{
    float sc[2];
    float a = angle;
    sincos(a, &sc[0], &sc[1]);
    const float &iy = in[1];
    float &oy = out[1];
    float c = sc[1], s = sc[0];
    float sy = s * iy;
    out[0] = c * in[0] - sy;
    oy = s * in[0] + c * iy;
}
