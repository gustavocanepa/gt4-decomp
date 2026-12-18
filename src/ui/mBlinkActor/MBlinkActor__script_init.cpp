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

extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mBlinkActorHandle__destroy(void *arg0, int arg1);
extern "C" void mBlinkActor__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_002797F8(Obj *arg0, void *arg1);

extern "C" void MBlinkActor__script_init(void *arg0, void *arg1, s32 n, void *arg3) {
    if (n > 0) {
        OHandle h0;
        Handle b;
        Handle *pb;
        mBlinkActor__initHandleFromCast(&h0, arg1);
        pb = &b;
        mWidget__initHandleFromCast(pb, arg3);
        {
            Obj *o = h0.p;
            VEntry *e = (VEntry *)(o->vtbl + 0x190);
            e->fn((char *)o + e->delta);
        }
        func_002797F8(h0.p, pb->p);
        mWidgetHandle__destroy(pb, 2);
        mBlinkActorHandle__destroy(&h0, 2);
    }
}
