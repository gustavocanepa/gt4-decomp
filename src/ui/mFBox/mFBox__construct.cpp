struct Derived { int base0; void *vtbl; };
extern "C" struct Derived *mBox__construct(struct Derived *self);
extern "C" char mFBox__vtable[];
extern "C" struct Derived *mFBox__construct(struct Derived *self)
{
    struct Derived *r = mBox__construct(self);
    self->vtbl = mFBox__vtable;
    return r;
}
