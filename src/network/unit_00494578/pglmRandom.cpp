/* compiler: ee-gcc2.96-no-strict-aliasing */
/* pglmRandom. VU0 random number: R advances, vf1.x gets 1.0 + 23 random mantissa bits, so the result is in
 * [0, 1). The paired seed routine is func_004AC41C.
 *
 * CONTRIVED, emits no code: the if/else on `unset` has two identical arms. `unset` is never
 * assigned on purpose (no instruction computes it; its value does not matter because both arms
 * are the same). jump2 merges the arms after register allocation and drops the branch, so the
 * output is the plain sequence mtc1 / li.s 1.0 / sub.s. Until then the arms make `f` and `one`
 * span basic blocks, so both are allocated by global-alloc instead of local-alloc: there `one`
 * (higher priority) avoids $f0 because `f` prefers it (f is the first operand of the subtract
 * that sets the return register), giving f = $f0 and 1.0 = $f1 as in retail. Written straight
 * (`mtc1; return f - 1.0f;`) local-alloc suggests $f0 to both and the shorter-lived 1.0 takes it.
 * The mtc1 has to be inside the arms: an arm holding only `one = 1.0f` is folded by jump1. */
#define MTC1_T0(dst) __asm__ volatile("mtc1 $8, %0" : "=f"(dst))

extern "C" float pglmRandom(void) {
    float f;
    float one;
    int unset;
    __asm__ volatile("vrnext.x $vf1, R");
    __asm__ volatile("qmfc2.ni $8, $vf1" : : : "$8");
    /* One source line on purpose: an asm statement carries its line number, and jump2 only
     * merges the two arms when the two mtc1 statements are identical including that line. */
    if (unset) { MTC1_T0(f); one = 1.0f; } else { MTC1_T0(f); one = 1.0f; }
    return f - one;
}
