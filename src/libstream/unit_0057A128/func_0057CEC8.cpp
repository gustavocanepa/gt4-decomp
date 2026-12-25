struct Range { int cur, min, max; bool repeat, outside; };
extern "C" bool func_0057CE78(Range *r, int index);
extern "C" bool func_0057CEC8(Range *r) {
    if (r->repeat)
        return false;
    int next = r->cur + 1;
    if (next >= r->max)
        return true;
    return !func_0057CE78(r, next);
}
