struct Range { int cur, min, max; bool repeat, outside; };
extern "C" int func_0057CE60(Range *r) {
    return r->max - r->min;
}
