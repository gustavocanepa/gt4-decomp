struct Derived { int base0; void *vtbl; };
extern "C" struct Derived *RefCounter__initWordAt0x0AndPointerAt0x4_00328420(struct Derived *self);
extern "C" char mAssign__vtable[];
extern "C" struct Derived *mAssign__construct(struct Derived *self)
{
    struct Derived *r = RefCounter__initWordAt0x0AndPointerAt0x4_00328420(self);
    self->vtbl = mAssign__vtable;
    return r;
}
