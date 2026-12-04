typedef float f32;
extern "C" int func_00422A20(f32 x);
static inline f32 maxOf(const f32 &a, const f32 &b) { return a < b ? b : a; }
static inline f32 wrap(f32 x, f32 lo, f32 hi) {
    f32 s = hi - lo;
    f32 r = x - lo;
    if (s != 0.0f) r -= s * (f32)func_00422A20(r / s);
    return r + lo;
}
extern "C" void func_0042B2D0(f32 *a, f32 *b, int n, f32 t) {
    if (n > 0) {
    f32 pi = maxOf(0x1.921fb4p+1f, 0.0f);
    int i = n;
    do {
        f32 x = wrap(*a, 0.0f, pi + pi);
        f32 y = wrap(*b, 0.0f, pi + pi);
        f32 d = x - y;
        if (d >= pi) x -= pi + pi;
        else if (d < -0x1.921fb4p+1f) x += pi + pi;
        *a = x * (1.0f - t) + y * t;
        a++; b++;
    } while (--i);
    }
}
