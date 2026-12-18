struct Obj {
    char pad0[0x6C];
    char mutex[0x40];
    int count;
};

extern "C" void acquireLock(void *mutex);
extern "C" void releaseLock(void *mutex);
extern "C" void func_0010AB78(Obj *self);

extern "C" void func_00102A48(Obj *self) {
    acquireLock(self->mutex);
    int n = self->count;
    if (n < 3) {
        self->count = ++n;
        if (n == 3)
            func_0010AB78(self);
    }
    releaseLock(self->mutex);
}
