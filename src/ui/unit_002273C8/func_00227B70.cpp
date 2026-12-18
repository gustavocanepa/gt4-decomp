struct Mutex;
extern "C" void acquireLock(Mutex *m);
extern "C" void releaseLock(Mutex *m);

struct Guard {
    Mutex *m;
    Guard(Mutex *mutex) : m(mutex) { acquireLock(m); }
    ~Guard() { releaseLock(m); }
};

struct Table;
extern "C" int func_005DA940(Table *t, int a, int b);

struct Obj {
    char pad[0x10];
    char table[0x110];
    char mutex[4];
};

extern "C" int func_00227B70(Obj *o, int a, int b)
{
    Table *t = (Table *)o->table;
    Guard g((Mutex *)o->mutex);
    return func_005DA940(t, a, b);
}
