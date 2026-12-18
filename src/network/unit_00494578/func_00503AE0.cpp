/* compiler: ee-gcc2.96-no-strict-aliasing */
struct O {
    char pad[0x954];
    int m954;
};
extern "C" void func_00503C48(O *) throw();
extern "C" void acquireLock(O *) throw();
extern "C" void releaseLock(O *) throw();

struct Guard {
    O *o;
    Guard(O *p) : o(p) { acquireLock(p); }
    ~Guard() { releaseLock(o); }
};

extern "C" void func_00503AE0(O *o) {
    Guard g(o);
    int v = o->m954 - 1;
    o->m954 = v;
    if (v == 0) {
        func_00503C48(o);
    }
}
