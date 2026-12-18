extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *);
};

struct Obj {
    char pad0[0x64];
    VEntry *vt;
    char pad68[0x4];
    char lock[0x38];
    int refs;
};

extern "C" void func_0010AD50(Obj *self)
{
    acquireLock(self->lock);
    if (self->refs != 0) {
        if (--self->refs == 0) {
            VEntry *e = &self->vt[20];
            e->fn((char *)self + e->delta);
        }
    }
    releaseLock(self->lock);
}
