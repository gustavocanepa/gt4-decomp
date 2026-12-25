/* compiler: ee-gcc2.96-no-strict-aliasing */
/*
 * Moves the selection index of a range by delta and returns whether it changed. An empty range
 * (min == max) is left alone and returns false. When repeat is set, outside records whether the moved
 * index left [min, max) and the index is brought back by whole range lengths; otherwise the index is
 * clamped to [min, max - 1].
 */
struct Range {
    int cur;
    int min;
    int max;
    bool repeat;
    bool outside;
};

extern "C" bool func_0057CF10(Range *r, int delta) {
    if (r->min == r->max)
        return false;
    int old = r->cur;
    r->cur = old + delta;
    if (r->repeat) {
        if (r->cur < r->min || r->cur >= r->max)
            r->outside = true;
        else
            r->outside = false;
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
