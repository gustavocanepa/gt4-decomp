/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Range { int cur, min, max; bool repeat, outside; };
struct Obj { char pad[0xBC]; Range r; float speed; float scale; int d8; int repeat; int e0; float width; float height; float offset; };
extern "C" Obj *func_00206868(Obj *);
extern "C" int func_00206880(Obj *);
extern "C" void mWidget__setWindowW(Obj *, float);
extern "C" void mWidget__setWindowH(Obj *, float);
extern "C" Obj *func_0025C300(Obj *);
extern "C" float func_002D6598(Obj *) throw();
extern "C" void func_0057CD90(Range *, int, int);
extern "C" void func_002D6770(Obj *self) {
    Range *r = &self->r;
    func_0057CD90(r, 0, func_00206880(self));
    if (self->repeat) r->repeat = true;
    else r->repeat = false;
    if (func_00206868(self)) self->offset = func_002D6598(self);
    int i = 0;
    Obj *child = func_00206868(self);
    while (child) {
        float w = self->width;
        float h = self->height;
        if (i == r->cur) {
            float k = self->scale;
            w *= k;
            h *= k;
        }
        ++i;
        mWidget__setWindowW(child, w);
        mWidget__setWindowH(child, h);
        child = func_0025C300(child);
    }
}
