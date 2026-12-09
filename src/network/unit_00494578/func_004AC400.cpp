/* compiler: ee-gcc2.96-no-strict-aliasing */
/* VU0 random number: R advances, vf1.x gets 1.0 + 23 random mantissa bits, so the result is in
 * [0, 1). The paired seed routine is func_004AC41C.
 *
 * The empty asm with a "+f" operand emits nothing. It adds two references to f, which gives f
 * the higher local-alloc priority so that it takes $f0 (the return register) and the 1.0
 * constant takes $f1, as in retail. Without it the volatile mtc1 keeps retail's order, but the
 * shorter-lived 1.0 wins $f0. */
extern "C" float func_004AC400(void) {
    float f;
    __asm__ volatile("vrnext.x $vf1, R");
    __asm__ volatile("qmfc2.ni $8, $vf1" : : : "$8");
    __asm__ volatile("mtc1 $8, %0" : "=f"(f));
    __asm__ volatile("" : "+f"(f));
    return f - 1.0f;
}
