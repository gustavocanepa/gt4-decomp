struct Range { int cur, min, max; bool repeat, outside; };
extern "C" bool func_0057CE78(Range *r, int index);
extern "C" bool func_0057CE80(Range *r) {
    if (r->repeat)
        return false;
    int cur = r->cur;
    if (r->min >= cur)
        return true;
    return !func_0057CE78(r, cur - 1);
}
