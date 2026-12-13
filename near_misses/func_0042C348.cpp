/* compiler: ee-gcc2.96-no-strict-aliasing */
/* NOT MATCHING: 15 of 81 instructions differ. Not part of the build. */
/*
 * Motion sample: looks up segment idx (func_0042A3D8), mirrors x when the segment's flag is set,
 * takes the two table entries at (int)y and (int)y + 1 (each clamped to 0..n-1), and calls
 * func_0042B440 (int (Motion *, int ia, float sa, int ib, float sb, float blend, Target *), see
 * its source) either with no blend (fraction 0 or equal entries) or blending by frac(y).
 *
 * What decides the shape:
 *  - the callee's real signature and 'return' on both calls (two sibcalls);
 *  - y reused for the fraction (y = y - (float)(int)y) keeps x in f21 / y in f20;
 *  - s->a read in place at both uses, not cached in a local;
 *  - j = i + 1 as its own variable; clamp as 'if (i < 0) return 0; if (last < i) return last;
 *    return i;' gives retail's daddu last / movz i.
 *
 * Left (15 rows): only GPR numbering in the two clamps: retail i a1, last v1, j a2, both clamp
 * results a3; here i v1, last a2, j a3, results a1/t1. Statement and declaration orders,
 * last-- forms, macro/explicit if clamps and a shared clamp variable do not change it.
 */
struct Seg { short *tbl; float a; float b; float c; unsigned short n; unsigned char flag; };
struct Obj { char p0[8]; char *segs; };
extern "C" Seg *func_0042A3D8(void *);
extern "C" int func_0042B440(Obj *, int, float, int, float, float, int);
static inline int clampIdx(int i, int last) {
    if (i < 0) return 0;
    if (last < i) return last;
    return i;
}
extern "C" int func_0042C348(Obj *o, int idx, float x, float y, int arg) {
    Seg *s = func_0042A3D8(o->segs + idx * 32);
    if (s->flag) x = (s->a + (s->a + s->c)) - x;
    int last = s->n - 1;
    int i = (int)y;
    int j = i + 1;
    int h0 = s->tbl[clampIdx(i, last)];
    int h1 = s->tbl[clampIdx(j, last)];
    y = y - (float)(int)y;
    x = (x - s->a) + s->b;
    if (h0 == h1) y = 0.0f;
    if (y == 0.0f) return func_0042B440(o, h0, x, 0, 0.0f, 0.0f, arg);
    return func_0042B440(o, h0, x, h1, x, y, arg);
}
