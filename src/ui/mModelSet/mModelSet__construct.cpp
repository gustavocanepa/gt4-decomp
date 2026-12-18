struct Derived { int base0; void *vtbl; };
extern "C" struct Derived *mData__construct(struct Derived *self);
extern "C" char mModelSet__vtable[];
extern "C" struct Derived *mModelSet__construct(struct Derived *self)
{
    struct Derived *r = mData__construct(self);
    self->vtbl = mModelSet__vtable;
    return r;
}
