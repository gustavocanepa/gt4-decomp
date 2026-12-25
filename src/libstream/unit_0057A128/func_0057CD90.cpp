struct Range { int cur, min, max; bool repeat, outside; };
extern "C" void func_0057CD48(Range *r);
extern "C" void func_0057CD90(Range *r, int min, int max) {
    if (max >= min) {
        r->min = min;
        r->max = max;
        func_0057CD48(r);
        return;
    }
    r->min = min;
    r->max = min;
    func_0057CD48(r);
}
