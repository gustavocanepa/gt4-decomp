struct Entry { short delta, index; void (*fn)(void *); };
struct RefCounter { int count; Entry *vtable; };
extern "C" void RefCounter__releaseWeak(void *);

extern "C" void RefCounter__finalRelease(RefCounter *self) {
    self->count = -1;
    Entry *cleanup = self->vtable + 2;
    cleanup->fn((char *)self + cleanup->delta);
    RefCounter__releaseWeak(self);
}
