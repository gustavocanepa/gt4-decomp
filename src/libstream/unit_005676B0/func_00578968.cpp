/* compiler: ee-gcc2.96-no-strict-aliasing */
struct Range { unsigned start, size; };
struct P8 { char *a; int b; P8() {} P8(char *x, int y) : a(x), b(y) {} };
struct ThreadParam {
    int status;
    void (*entry)(void *);
    char *stack;
    int stackSize;
    void *gp;
    int priority;
    char pad18[0x18];
};
struct Thread {
    char pad0[0x30];
    unsigned handle;
    char pad34[4];
    P8 arg;
    char pad40[4];
    int ownsStack;
    P8 stack;
};
extern "C" Range *func_00579CB8(Range *out, const Range *in, unsigned align);
extern "C" void *func_00578CF0(int a, int b);
extern "C" int func_005785F0(int priority);
extern "C" void func_00574FC8(Thread *t, int v);
extern "C" void func_00577F80(void);
extern "C" int func_005ADAA0(ThreadParam *param);
extern "C" void *func_005A48D8(void *, int, unsigned);
extern "C" void func_005786F0(void *);
extern char D_006DDDF0[];
extern unsigned D_00874950[];

/* Creates a thread whose control block sits at the top of its (optionally allocated) stack. */
extern "C" Thread *func_00578968(const P8 *arg, const Range *stack, int priority) {
    int owns = 0;
    char *base = (char *)stack->start;
    unsigned size = stack->size;
    if (size == 0) size = 0x2000;
    if (base == 0) {
        base = (char *)func_00578CF0(0x10, size);
        owns = 1;
    }
    Range want;
    want.start = (unsigned)base;
    want.size = size;
    Range got;
    func_00579CB8(&got, &want, 0x10);
    ThreadParam param;
    unsigned header = 0x50;
    unsigned usable = 0;
    if (got.size > header) usable = got.size - header;
    char *top = (char *)got.start;
    func_005A48D8(&param, 0, sizeof(param));
    param.entry = func_005786F0;
    param.gp = D_006DDDF0;
    param.stack = top;
    param.stackSize = usable;
    Thread *t = (Thread *)(top + usable);
    param.priority = func_005785F0(priority);
    if (t) func_00574FC8(t, 0);
    int id;
    while ((id = func_005ADAA0(&param)) == -1)
        func_00577F80();
    unsigned gen = D_00874950[id];
    gen = (gen + 1) & 0xFFFF;
    D_00874950[id] = gen;
    t->handle = id | (gen << 8);
    t->arg = *arg;
    t->ownsStack = owns;
    t->stack = P8(base, usable);
    return t;
}
