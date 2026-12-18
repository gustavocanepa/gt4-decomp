#include "gt4/RaceMeterBase.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceMeterBase__vtable;

extern "C" void RaceMeterBase__dtor(struct RaceMeterBase *self, int deleteFlags) {
    self->unk14_pvoid = &RaceMeterBase__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
