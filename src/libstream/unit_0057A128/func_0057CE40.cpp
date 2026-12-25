struct Range { int cur, min, max; bool repeat, outside; };
extern "C" void func_0057CD48(Range *r);
extern "C" void func_0057CE40(Range *r, int cur) {
    r->cur = cur;
    func_0057CD48(r);
}
