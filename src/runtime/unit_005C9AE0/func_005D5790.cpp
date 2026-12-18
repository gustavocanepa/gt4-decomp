typedef int s32;

struct Obj {
    char pad0[4];
};

typedef void (Obj::*PM)(void);

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern "C" void mCompositeHandle__destroy(void *arg0, int arg1);
extern "C" void mComposite__initHandleFromCast(void *arg0, void *arg1);

static inline Obj *hget(Handle *h) { return h->p; }

extern "C" void func_005D5790(void *arg0, void *arg1, s32 arg2, s32 arg3, PM pmf) {
    Handle o;
    Handle *po = &o;

    mComposite__initHandleFromCast(po, arg1);
    (hget(po)->*pmf)();
    mCompositeHandle__destroy(po, 2);
}
