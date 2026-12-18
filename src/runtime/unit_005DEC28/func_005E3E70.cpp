#include "types.h"

struct Obj {
    char pad0[4];
};

typedef void (Obj::*PM)(float);

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern "C" void mBlinkActorHandle__destroy(void *arg0, int arg1);
extern "C" void mBlinkActor__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HFloat__dtor(void *arg0, int arg1);
extern "C" void hFloat__initHandleFromCast(void *arg0, void *arg1);
extern "C" float adhoc__readFloatAt0x10(void *arg0);

static inline Obj *hget(Handle *h) { return h->p; }

static inline float chk(Handle *ph, void *a3) {
    hFloat__initHandleFromCast(ph, a3);
    return adhoc__readFloatAt0x10(ph->p);
}

extern "C" void func_005E3E70(void *arg0, void *arg1, s32 arg2, void *arg3, PM pmf) {
    if (arg2 > 0) {
        Handle o;
        Handle h;
        Handle *po = &o;
        Handle *ph;
        mBlinkActor__initHandleFromCast(po, arg1);
        ph = &h;
        (hget(po)->*pmf)(chk(ph, arg3));
        HFloat__dtor(ph, 2);
        mBlinkActorHandle__destroy(po, 2);
    }
}
