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

extern "C" void func_006136C0(Obj *o, int a);

extern "C" void func_006136C0(Obj *o, int a)
{
    Guard g((Lock *)o->lock);
    func_006136C0(o, a);
}
