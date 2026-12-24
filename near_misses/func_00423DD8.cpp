/* NOT MATCHING: 2 of 34 instructions differ. Not part of the build.
 * D344 (D343 ruling): the idiom of the matched sibling func_00425670 (same sincos func_0057D8A0):
 * the angle copied into a local bound to sincos's const float & (retail's addressable copy,
 * swc1 $f0, 0x10($sp)), s and c read from sc[], and the single-use value s * in[1] named first.
 * Supersedes the D92 objection to the parameter copy (matched precedent) and the inline Rot form (9).
 * Left: retail loads c (sp+4) before s (sp+0); here s loads first (sched2 tie). */
extern "C" void func_0057D8A0(float a, float *s, float *c);
static inline void sincos(const float &a, float *s, float *c) { func_0057D8A0(a, s, c); }
struct Vec2 { float v[2]; float &operator[](int i) { return v[i]; } const float &operator[](int i) const { return v[i]; } };
extern "C" void func_00423DD8(Vec2 &out, const Vec2 &in, const float &angle) {
    float sc[4];
    float a = angle;
    sincos(a, &sc[0], &sc[1]);
    float s = sc[0], c = sc[1];
    float sy = s * in[1];
    out[0] = c * in[0] - sy;
    out[1] = s * in[0] + c * in[1];
}
