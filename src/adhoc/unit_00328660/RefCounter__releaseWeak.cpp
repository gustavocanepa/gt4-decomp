/* compiler: ee-gcc2.96-no-strict-aliasing */
struct VEntry { short delta, index; void *fn; };
struct RefCounter { int count; VEntry *vtable; };
extern "C" int func_005B72A8(void);
extern "C" void RefCounter__releaseWeak(RefCounter *self) {
    int enabled = func_005B72A8();
    VEntry *weakDec = self->vtable + 7;
    int destroy = ((int (*)(void *))weakDec->fn)((char *)self + weakDec->delta);
    if (enabled) __asm__ volatile("ei");
    if (destroy && self) {
        VEntry *destructor = self->vtable + 1;
        ((void (*)(void *, int))destructor->fn)((char *)self + destructor->delta, 3);
    }
}
