#include "types.h"

extern "C" void mNetworkHandle__destroy(void *, int);
extern "C" void mNetwork__initHandleFromCast(void *, void *);

struct Obj {
    char pad0[0x1C8];
    s32 unk1C8;
    s32 unk1CC;
};

struct A {
    Obj *p;
    s32 pad[3];
};

extern "C" void MNetwork__imClose(void *arg0, void *arg1)
{
    A a;
    mNetwork__initHandleFromCast(&a, arg1);
    a.p->unk1CC = -1;
    mNetworkHandle__destroy(&a, 2);
    mNetwork__initHandleFromCast(&a, arg1);
    a.p->unk1C8 = 0;
    mNetworkHandle__destroy(&a, 2);
}
