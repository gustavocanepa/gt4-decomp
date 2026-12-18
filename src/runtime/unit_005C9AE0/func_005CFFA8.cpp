typedef int s32;

struct Obj {
    char pad0[4];
};

typedef void (Obj::*PM)(int);

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern "C" void mGTShirtHandle__destroy(void *arg0, int arg1);
extern "C" void mGTShirt__initHandleFromCast(void *arg0, int arg1);

static inline Obj *hget(Handle *h) { return h->p; }

extern "C" void func_005CFFA8(void *arg0, s32 arg1, s32 arg2, s32 arg3, PM pmf) {
    if (arg2 > 0) {
        Handle o;
        Handle *po = &o;
        mGTShirt__initHandleFromCast(po, arg1);
        (hget(po)->*pmf)(arg3);
        mGTShirtHandle__destroy(po, 2);
    }
}
