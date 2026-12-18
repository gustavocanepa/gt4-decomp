extern "C" void mPipe__initHandleFromCast(void *);
extern "C" void mPipeHandle__destroy(void *, int);
extern "C" void acquireLock(void *);
extern "C" void releaseLock(void *);

struct Lock {
    void *const m;
    Lock(void *mutex) : m(mutex) { acquireLock(m); }
    ~Lock() { releaseLock(m); }
};

struct Range {
    int first;
    int last;
    int end;
};

struct Pool {
    char pad0[0x10];
    Range range;
    char pad1c[0x104];
    char mutex[0x10];
};

struct Handle {
    Pool *p;
    int pad[3];
};

extern "C" void MPipe__clear(void)
{
    Handle h;
    mPipe__initHandleFromCast(&h);
    {
        Pool *p = h.p;
        Range *r = &p->range;
        Lock lock(p->mutex);
        r->first = 0;
        r->last = 0;
        r->end = 0;
    }
    mPipeHandle__destroy(&h, 2);
}
