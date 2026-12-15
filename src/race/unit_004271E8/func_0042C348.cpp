/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Plays curve `curve` of a clip at time t (x position) and frame f: mirrors x for mirrored
 * curves, then samples the two key indices around f (clamped to the table) and blends them
 * through func_0042B440 (the fraction is 0 when both keys are the same). */
struct Curve { short *keys; float x0; float x8; float xC; unsigned short count; unsigned char mirror; };
struct Clip { char pad0[8]; char *curves; };

extern "C" Curve *GT4_Motion__PlayList__getElement(char *entry);
struct Target;
extern "C" int func_0042B440(Clip *clip, int ia, float sa, int ib, float sb, float blend, Target *t);

static inline int clamp_index(int i, int last)
{
    if (i < 0) return 0;
    if (i > last) return last;
    return i;
}

extern "C" int func_0042C348(Clip *clip, int curve, Target *t, float x, float f)
{
    Curve *c = GT4_Motion__PlayList__getElement(clip->curves + curve * 32);
    unsigned short count;
    int last;
    int k1;
    int i, next;
    if (c->mirror)
        x = c->x0 + (c->x0 + c->xC) - x;
    i = (int)f;
    count = c->count;
    next = i + 1;
    last = count - 1;
    i = c->keys[clamp_index(i, last)];   /* the frame index is not needed after this: it becomes key 0 */
    k1 = c->keys[clamp_index(next, last)];
    x = x - c->x0 + c->x8;
    f = f - (float)(int)f;
    if (i == k1) f = 0.0f;
    if (f == 0.0f)
        return func_0042B440(clip, i, x, 0, 0.0f, 0.0f, t);
    return func_0042B440(clip, i, x, k1, x, f, t);
}
