/* compiler: ee-gcc2.9-991111 */
/* NOT MATCHING: 10 of 22 instructions differ. Not part of the build. */
/* D209 ruling: asm-only / out of scope under the current policy. Retail merges the sign and the
 * leading-zero count with sra $at, $a1, 31; or $a0, $a0, $at; gcc never allocates $at, so that
 * sequence is asm text (a multi-instruction asm block or an assembler macro), which the rules do
 * not accept. Not added to config/asm_functions.txt (ruling 1). */
typedef unsigned int u32;
extern "C" u32 func_00579330();
static inline u32 plzcw(u32 x) { u32 r; __asm__("plzcw %0, %1" : "=r"(r) : "r"(x)); return r; }
extern "C" float func_00578598(void) {
    u32 v = func_00579330();
    if (v != 0) {
        u32 n = (plzcw(v) & 0x1F) | ((int)v >> 31);
        u32 e = 0x7D - n;
        v = (e << 23) | ((v << -e) >> 9);
    }
    union { u32 i; float f; } u;
    u.i = v;
    return u.f;
}
