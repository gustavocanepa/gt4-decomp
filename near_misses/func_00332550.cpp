/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 13 of 101 instructions differ. Not part of the build. */
/*
 * Camera projection setup with nine float arguments (a8 on the stack): func_003326E8(a3), read
 * the matrix (func_004A7550), half-height h = rsqrt.s(a2 * 0.001, a3^2 + 1) * 0.5, scale
 * s = h * m[5] / (2 * a1) applied to a5/a6 and corrected by aspect = a4 / a3, offsets added to
 * m[8]/m[9] (divided by a0, which is clamped to 10000 below 0.1), then func_004A74B4(&m) and
 * func_004A7844(a5, a6, 0). rsqrt.s is a single-instruction intrinsic.
 *
 * What decides the shape: both calls first and the a0 clamp right after them; the doubled
 * a8/a7, h, width and aspect as new locals in that order (aspect last: the scheduler still
 * hoists its div.s above the first call while a3 * a3 stays after the matrix getter);
 * a5 *= s before a6 *= s.
 *
 * Left (13 rows): homes of a1 (f25) and a6 (f27) are swapped with a6/a8 in the prologue, the
 * doubled a8 is computed after the rsqrt (retail: in the jal delay slot, in place in f23) and
 * the 0.1 / 0.5 constants take f2/f3 the other way round. In-place a8 / a4, width inline or as
 * a local, h split around the rsqrt: all 13 or worse.
 */
static inline float rsqrtf(float a, float b) { float r; __asm__("rsqrt.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
struct M { float m[16]; };
extern "C" void func_003326E8(float);
extern "C" void func_004A7550(M *);
extern "C" void func_004A74B4(M *);
extern "C" void func_004A7844(float, float, float);
extern "C" void func_00332550(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float a8) {
    M m;
    func_003326E8(a3);
    func_004A7550(&m);
    if (a0 < 0.1f) a0 = 10000.0f;
    float d = a8 + a8;
    float c = a7 + a7;
    float h = rsqrtf(a2 * 0.001f, a3 * a3 + 1.0f) * 0.5f;
    float width = a1 + a1;
    float aspect = a4 / a3;
    float s = h * m.m[5] / width;
    a5 *= s;
    a6 *= s;
    if (1.0f < aspect) a5 = a5 / aspect;
    else a6 = a6 * aspect;
    m.m[8] += a5 / a0 * m.m[0] + c;
    m.m[9] += a6 / a0 * m.m[5] + d;
    func_004A74B4(&m);
    func_004A7844(a5, a6, 0.0f);
}
