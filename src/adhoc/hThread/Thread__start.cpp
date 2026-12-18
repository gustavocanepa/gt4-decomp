/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;

struct Obj {
    s32 field0;
    char *vtbl;
};
struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, void *, s32, s32);
};
struct StackFrame {
    char first[0x10];
    Obj *object;
    char pad[0xC];
};

extern char HSymbol__run_00322068[];
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void func_0030B410(Obj *, void *, void *);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void hThreadHandle__destroy(void *, int) throw();
extern "C" void hThread__initHandleFromCast(void *, void *) throw();

extern "C" void Thread__start(void *arg0, Obj **arg1, s32 arg2, s32 arg3) {
    StackFrame sp;
    hThread__initHandleFromCast(&sp, arg1);
    Obj **p = &sp.object;
    RefHandle__initEmpty_0030BB18(p);
    func_0030B410(*arg1, p, HSymbol__run_00322068);
    Obj *o = *p;
    VEntry *e = (VEntry *)(o->vtbl + 0xA0);
    e->fn((char *)o + e->delta, &sp, arg2, arg3);
    RefHandle__destroy_00309378(p, 2);
    hThreadHandle__destroy(&sp, 2);
}
