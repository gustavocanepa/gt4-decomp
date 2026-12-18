#include "types.h"

struct Obj {
    char pad0[4];
};

typedef void (Obj::*PM)(void);

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern "C" void mSlideShowFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mSlideShowFace__initHandleFromCast(void *arg0, void *arg1);

static inline Obj *hget(Handle *h) { return h->p; }

extern "C" void func_005CE270(void *arg0, void *arg1, s32 arg2, s32 arg3, PM pmf) {
    Handle o;
    Handle *po = &o;

    mSlideShowFace__initHandleFromCast(po, arg1);
    (hget(po)->*pmf)();
    mSlideShowFaceHandle__destroy(po, 2);
}
