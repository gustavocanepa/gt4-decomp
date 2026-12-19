/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Moves a bounded index by delta. Returns false for an empty range.
 * With wrap set, the index wraps around [min, max) and outside records
 * whether the unwrapped value left the range; otherwise it is clamped to
 * [min, max - 1]. Returns whether the index changed.
 */
typedef int s32;

struct Range {
    s32 cur;
    s32 min;
    s32 max;
    s32 wrap;
    s32 outside;
};

extern "C" bool func_0057CF10(Range *r, s32 delta) {
    if (r->min == r->max)
        return false;
    s32 old = r->cur;
    r->cur = old + delta;
    if (r->wrap) {
        if (r->cur < r->min || r->cur >= r->max)
            r->outside = 1;
        else
            r->outside = 0;
        while (r->cur < r->min)
            r->cur += r->max - r->min;
        while (r->cur >= r->max)
            r->cur -= r->max - r->min;
    } else {
        if (r->cur < r->min)
            r->cur = r->min;
        if (r->cur >= r->max)
            r->cur = r->max - 1;
    }
    return old != r->cur;
}
