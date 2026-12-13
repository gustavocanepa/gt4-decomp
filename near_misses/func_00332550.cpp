/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 4 of 101 instructions differ. Not part of the build. */
/*
 * Camera projection setup with nine float arguments (a8 on the stack): func_003326E8(a3), read
 * the matrix (func_004A7550), clamp a0 (< 0.1 -> 10000), half-height h = rsqrt.s(a2 * 0.001,
 * a3^2 + 1) * 0.5, scale s = h * m[5] / (2 * a1) applied to a5/a6 and corrected by
 * aspect = a4 / a3, offsets added to m[8]/m[9], then func_004A74B4(&m) and
 * func_004A7844(a5, a6, 0). rsqrt.s is a single-instruction intrinsic.
 *
 * What decides the shape: after both calls, d = a8 + a8 and width = a1 + a1 come BEFORE the a0
 * clamp (fixes every callee-saved FPR home and puts a8 + a8 in the second jal's delay slot),
 * then c, h, aspect after the clamp (sched1 hoists them into the clamp's block).
 *
 * Left (4 rows): the 0.1 and 0.5 constants take f2/f3 the other way round (local-alloc:
 * 0.5's sched1 lifetime is longer than 0.1's). All statement orders, operand orders, h split,
 * inline/macro/direct asm forms and m accessors tried: same 4 or worse.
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
    float d = a8 + a8;
    float width = a1 + a1;
    if (a0 < 0.1f) a0 = 10000.0f;
    float c = a7 + a7;
    float h = rsqrtf(a2 * 0.001f, a3 * a3 + 1.0f) * 0.5f;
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

