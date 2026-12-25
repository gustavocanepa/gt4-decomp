struct Range { int cur, min, max; bool repeat, outside; };
struct Slider { char pad0[0xCC]; Range range; };
extern "C" bool func_0057CF10(Range *, int);
extern "C" bool func_002DF9F0(Slider *self, int step) {
    return func_0057CF10(&self->range, -step);
}
