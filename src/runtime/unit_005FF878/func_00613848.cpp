extern "C" void acquireLock(void *mutex);
extern "C" void releaseLock(void *mutex);

struct Lock {
    void *m;
    Lock(void *mutex) : m(mutex) { acquireLock(m); }
    ~Lock() { releaseLock(m); }
};

struct Stream {
    char pad0[0x1C];
    char mutex[4];
};

extern "C" int func_0057B440(Stream *s, void *a, int b);

extern "C" int func_00613848(Stream *s, void *a, int b)
{
    Lock lock(s->mutex);
    return func_0057B440(s, a, b);
}
