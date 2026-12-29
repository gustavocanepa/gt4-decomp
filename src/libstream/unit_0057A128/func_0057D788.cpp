/* compiler: ee-gcc2.96-no-strict-aliasing */
/* fmodf by binary long division on the mantissas (no denormal support: a zero exponent gives
 * a signed zero). */
static inline float absolute(float x) { float r; __asm__("abs.s %0,%1" : "=f"(r) : "f"(x)); return r; }
static inline int bits_of(float x) { int r; __asm__("mfc1 %0,%1" : "=r"(r) : "f"(x)); return r; }
static inline float float_of(int b) { float r; __asm__("mtc1 %1,%0" : "=f"(r) : "r"(b)); return r; }

extern "C" float func_0057D788(float x, float y) {
    float ax, ay, r;
    int bx, by, sign, my, mx, ey, ex;
    ax = absolute(x);
    ay = absolute(y);
    if (ax < ay)
        return x;
    bx = bits_of(ax);
    by = bits_of(ay);
    ex = bx >> 23;
    mx = (bx & 0x7FFFFF) | 0x800000;
    ey = by >> 23;
    my = (by & 0x7FFFFF) | 0x800000;
    sign = bits_of(x) & 0x80000000;
    r = float_of(sign);
    if (ey == 0)
        goto out;
    for (;;) {
        if (mx >= my) {
            mx -= my;
            if (mx == 0)
                goto out;
        }
        if (ey >= ex)
            break;
        mx <<= 1;
        ex--;
    }
    // Normalize in pairs; the original has a peeled first step followed by
    // two shift/decrement/test steps in the loop, each checking underflow.
    while (mx <= 0x7FFFFF) {
        mx <<= 1;
        if (--ex == 0)
            goto out;
        if (mx > 0x7FFFFF)
            break;
        mx <<= 1;
        if (--ex == 0)
            goto out;
    }
    mx -= 0x800000;
    r = float_of(sign | ex << 23 | mx);
out:
    return r;
}
