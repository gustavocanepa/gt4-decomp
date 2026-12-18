extern "C" void acquireLock(void *mutex); /* lock */
extern "C" void releaseLock(void *mutex); /* unlock */

struct ScopedLock {
    void *mutex;
    ScopedLock(void *m) : mutex(m) { acquireLock(mutex); }
    ~ScopedLock() { releaseLock(mutex); }
};

struct Obj {
    char pad0[0x1C];
    char mutex[4];
};

extern "C" void func_0057B410(Obj *self, void *item);

extern "C" void func_00613780(Obj *self, void *item) {
    ScopedLock lock(self->mutex);
    if (item)
        func_0057B410(self, item);
}
