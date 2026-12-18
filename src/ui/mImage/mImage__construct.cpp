struct Derived { int base0; void *vtbl; };
extern "C" struct Derived *mData__construct(struct Derived *self);
extern "C" char mImage__vtable[];
extern "C" struct Derived *mImage__construct(struct Derived *self)
{
    struct Derived *r = mData__construct(self);
    self->vtbl = mImage__vtable;
    return r;
}
