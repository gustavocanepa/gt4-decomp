/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 36 of 59 instructions differ (local isolated check). Not part of the build.
 * Single-step normalization and direct repacking; not the searched two-step form. */
/*
 * fmodf: the remainder of x / y, carrying the sign of x. Works on the raw
 * IEEE bits: when |x| < |y| x is returned unchanged; otherwise the
 * mantissa of |y| is subtracted out of the mantissa of |x| by shift and
 * subtract, one exponent step at a time, and the remainder is normalised
 * and repacked. A zero divisor exponent, an exact remainder of zero or a
 * result too small to normalise give a zero with the sign of x.
 */
#include "types.h"

static inline f32 absolute(f32 x) { f32 a; __asm__("abs.s %0,%1" : "=f"(a) : "f"(x)); return a; }
static inline s32 float_bits(f32 f) { s32 i; __asm__("mfc1 %0,%1" : "=r"(i) : "f"(f)); return i; }
static inline f32 bits_float(s32 i) { f32 f; __asm__("mtc1 %1,%0" : "=f"(f) : "r"(i)); return f; }

f32 func_0057D788(f32 x, f32 y) {
    f32 ax, ay, result;
    s32 ix, iy, sign, mx, my, ex, ey;

    ax = absolute(x);
    ay = absolute(y);
    if (ax < ay)
        return x;
    ix = float_bits(ax);
    iy = float_bits(ay);
    ey = iy >> 23;
    ex = ix >> 23;
    mx = (ix & 0x7FFFFF) | 0x800000;
    my = (iy & 0x7FFFFF) | 0x800000;
    sign = float_bits(x) & 0x80000000;
    result = bits_float(sign);
    if (ey == 0)
        goto done;

    /* long division of the mantissas, one bit per exponent step */
    for (;;) {
        if (mx >= my) {
            mx -= my;
            if (mx == 0)
                goto done;
        }
        if (ex <= ey)
            break;
        mx <<= 1;
        ex--;
    }

    /* Normalise one exponent step at a time; underflow flushes to zero. */
    while (mx < 0x800000) {
        mx <<= 1;
        if (--ex == 0)
            goto done;
    }
    result = bits_float(sign | (ex << 23) | (mx - 0x800000));
done:
    return result;
}
