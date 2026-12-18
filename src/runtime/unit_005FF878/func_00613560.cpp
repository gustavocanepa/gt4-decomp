struct Lock;
extern "C" void acquireLock(Lock *l);
extern "C" void releaseLock(Lock *l);

struct Guard {
    Lock *l;
    Guard(Lock *lock) : l(lock) { acquireLock(l); }
    ~Guard() { releaseLock(l); }
};

struct Obj {
    char pad[0x1C];
    char lock[4];
};

extern "C" void func_0057B348(Obj *o, int a, int b, int c);

extern "C" void func_00613560(Obj *o, int a, int b, int c)
{
    Guard g((Lock *)o->lock);
    func_0057B348(o, a, b, c);
}
