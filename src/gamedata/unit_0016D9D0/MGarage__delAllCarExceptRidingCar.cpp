#include "types.h"

struct Obj { char pad[0x10]; s32 m10; };
struct Guard { Obj *p; s32 pad[3]; };

extern "C" void mGarage__initHandleFromCast(Guard *);
extern "C" void mGarageHandle__destroy(Guard *, s32);
extern "C" void func_00435710(s32);

extern "C" void MGarage__delAllCarExceptRidingCar(void) {
    Guard g;
    s32 v;
    mGarage__initHandleFromCast(&g);
    v = g.p->m10;
    mGarageHandle__destroy(&g, 2);
    func_00435710(v);
}
