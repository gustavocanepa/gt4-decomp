/* compiler: ee-gcc2.96-no-strict-aliasing */
struct VEntry { short delta, index; void *fn; };
struct RefCounter { int count; VEntry *vtable; };
extern "C" int func_005B72A8(void);
extern "C" void RefCounter__retainWeak(RefCounter *self) {
    int enabled = func_005B72A8();
    VEntry *weakInc = self->vtable + 6;
    ((void (*)(void *))weakInc->fn)((char *)self + weakInc->delta);
    if (enabled) __asm__ volatile("ei");
}
