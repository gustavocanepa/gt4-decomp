struct Derived { int base0; void *vtbl; };
extern "C" struct Derived *RefCounter__initWordAt0x0AndPointerAt0x4_00328420(struct Derived *self);
extern "C" char mEval__vtable[];
extern "C" struct Derived *mEval__construct(struct Derived *self)
{
    struct Derived *r = RefCounter__initWordAt0x0AndPointerAt0x4_00328420(self);
    self->vtbl = mEval__vtable;
    return r;
}
