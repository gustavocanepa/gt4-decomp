#include "types.h"

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct OHandle {
    Obj *p;
    char pad[0xC];
};

struct Handle {
    void *p;
    char pad[0xC];
};

extern "C" void mCompositeHandle__destroy(void *arg0, int arg1);
extern "C" void mComposite__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mButtonActorHandle__destroy(void *arg0, int arg1);
extern "C" void mButtonActor__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0027E748(Obj *arg0, void *arg1);

extern "C" void MButtonActor__script_init(void *arg0, void *arg1, s32 n, void *arg3) {
    if (n > 0) {
        OHandle h0;
        Handle b;
        Handle *pb;
        mButtonActor__initHandleFromCast(&h0, arg1);
        pb = &b;
        mComposite__initHandleFromCast(pb, arg3);
        {
            Obj *o = h0.p;
            VEntry *e = (VEntry *)(o->vtbl + 0x190);
            e->fn((char *)o + e->delta);
        }
        func_0027E748(h0.p, pb->p);
        mCompositeHandle__destroy(pb, 2);
        mButtonActorHandle__destroy(&h0, 2);
    }
}
