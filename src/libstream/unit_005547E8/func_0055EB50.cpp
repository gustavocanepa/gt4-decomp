/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" void func_00547B58();
extern "C" void func_00568080();
extern "C" int func_005782E8(int,int);
extern "C" void func_005783A0(int);
extern "C" void func_00578500(int);
extern "C" int func_005AD980(int,int (*)(void),int);
extern "C" int func_005AD9A0(int,int);
extern "C" int func_005B72A8();
extern int D_00654A3C;
extern int D_00654A40;
struct Flag { int v; };
extern volatile Flag D_00654A38;
extern "C" int func_0055EB08(void);
static inline int active(volatile Flag *const p) { return p->v; }
extern "C" void func_0055EB50(void *) {
    { int *q = &D_00654A40; *q = func_005782E8(0, 255); }
    int saved = func_005AD980(2, func_0055EB08, -1);
    while (active(&D_00654A38)) {
        func_00578500(D_00654A40);
        int enabled = func_005B72A8();
        int *count=&D_00654A3C;
        --*count;
        if (enabled) __asm__ volatile("ei");
        func_00547B58();
        func_00568080();
    }
    int *q = &D_00654A40;
    func_00578500(*q);
    int enabled = func_005B72A8();
    --D_00654A3C;
    if (enabled) __asm__ volatile("ei");
    func_005AD9A0(2, saved);
    func_005783A0(*q);
}
