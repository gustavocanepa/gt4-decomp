/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 3 of 7 instructions differ. Not part of the build. */
/* The float whose bits are in $t0 (left there by the qmfc2.ni before it). */
static inline float t0_to_float(void)
{
    float f;
    __asm__("mtc1 $8, %0" : "=f"(f) : : "$8");
    return f;
}

/* VU0 random number: R advances, vf1.x gets 1.0 + 23 random mantissa bits, so the result is in
 * [0, 1). */
extern "C" float func_004AC400(void) {
    __asm__ volatile("vrnext.x $vf1, R");
    __asm__ volatile("qmfc2.ni $8, $vf1" : : : "$8");
    return t0_to_float() - 1.0f;
}
