/* Sets the flags of the global state D_0086C8E0 under its lock D_0086C8D8 (a scope guard: locks on
   construction, unlocks on destruction), then passes the state to func_00574EE8. */
struct Lock { int word[2]; };
extern Lock D_0086C8D8;

struct S_86C8E0 {
    char pad[0x30];
    char f0;
    char f1;
    char f2;
    char f3;
    char f4;
    char f5;
};
extern S_86C8E0 D_0086C8E0;

extern "C" void func_00576100(Lock *);
extern "C" void func_00576140(Lock *);
extern "C" void func_00574EE8(void *arg0);

struct Guard {
    Lock *lock;
    Guard(Lock *l) { lock = l; func_00576100(l); }
    ~Guard() { func_00576140(lock); }
};

extern "C" void func_00547900(void) {
    {
        Guard guard(&D_0086C8D8);
        D_0086C8E0.f0 = 1;
        D_0086C8E0.f3 = 1;
        D_0086C8E0.f1 = 0;
        D_0086C8E0.f4 = 0;
        D_0086C8E0.f5 = 0;
    }
    func_00574EE8(&D_0086C8E0);
}
