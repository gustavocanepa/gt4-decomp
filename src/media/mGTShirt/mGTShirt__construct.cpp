struct Derived { int base0; void *vtbl; };
extern "C" struct Derived *mEyetoyImageProcessor__construct(struct Derived *self);
extern "C" char mGTShirt__vtable[];
extern "C" struct Derived *mGTShirt__construct(struct Derived *self)
{
    struct Derived *r = mEyetoyImageProcessor__construct(self);
    self->vtbl = mGTShirt__vtable;
    return r;
}
