/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Motion sample: looks up segment idx (GT4_Motion__PlayList__getElement), mirrors x when the segment's flag is set,
 * takes the two table entries at (int)y and (int)y + 1 (each clamped to 0..n-1), and calls
 * func_0042B440 (int (Motion *, int ia, float sa, int ib, float sb, float blend, Target *), see
 * its source) either with no blend (fraction 0 or equal entries) or blending by frac(y).
 *
 * What decides the shape:
 *  - the callee's real signature and 'return' on both calls (two sibcalls);
 *  - y reused for the fraction (y = y - (float)(int)y) keeps x in f21 / y in f20;
 *  - s->a read in place at both uses, not cached in a local;
 *  - j = i + 1 as its own variable; clamp as 'if (i < 0) return 0; if (last < i) return last;
 *    return i;' gives retail's daddu last / movz i;
 *  - i and j are reused to hold the two table entries (i = tbl[clamp(i)], j = tbl[clamp(j)]):
 *    the longer-lived merged pseudos drop below last/s in global-alloc priority, giving retail's
 *    i a1, last v1, j a2 and both clamp results in a3.
 */
struct Seg { short *tbl; float a; float b; float c; unsigned short n; unsigned char flag; };
struct Obj { char p0[8]; char *segs; };
extern "C" Seg *GT4_Motion__PlayList__getElement(void *);
extern "C" int func_0042B440(Obj *, int, float, int, float, float, int);
static inline int clampIdx(int i, int last) {
    if (i < 0) return 0;
    if (last < i) return last;
    return i;
}
extern "C" int func_0042C348(Obj *o, int idx, float x, float y, int arg) {
    Seg *s = GT4_Motion__PlayList__getElement(o->segs + idx * 32);
    if (s->flag) x = (s->a + (s->a + s->c)) - x;
    int last = s->n - 1;
    int i = (int)y;
    int j = i + 1;
    i = s->tbl[clampIdx(i, last)];
    j = s->tbl[clampIdx(j, last)];
    y = y - (float)(int)y;
    x = (x - s->a) + s->b;
    if (i == j) y = 0.0f;
    if (y == 0.0f) return func_0042B440(o, i, x, 0, 0.0f, 0.0f, arg);
    return func_0042B440(o, i, x, j, x, y, arg);
}
