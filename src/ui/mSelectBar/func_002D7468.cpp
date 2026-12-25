/* compiler: ee-gcc2.96-nogcse */
struct Range { int cur, min, max; bool repeat, outside; };
struct Obj { char pad[0xBC]; Range r; char padD0[0x20]; signed char *disabled; };
extern "C" void func_002D73C8(Obj *, int, int) throw();
extern "C" void func_0057CE40(Range *, int);
extern "C" bool func_0057CF10(Range *, int);
extern "C" bool func_002D7468(Obj *self, int step) {
    Range *r = &self->r;
    int old = r->cur;
    bool result = func_0057CF10(r, step);
    signed char *disabled = self->disabled;
    if (disabled) {
        int index = r->cur;
        while (disabled[index]) {
            ++index;
            if (index >= r->max) {
                func_0057CE40(r, old);
                return false;
            }
        }
        func_0057CE40(r, index);
    }
    func_002D73C8(self, old, r->cur);
    return result;
}
