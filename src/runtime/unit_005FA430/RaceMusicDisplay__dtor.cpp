#include "gt4/RaceMusicDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceMusicDisplay__vtable;

extern "C" void RaceMusicDisplay__dtor(struct RaceMusicDisplay *self, int deleteFlags) {
    self->unk14 = &RaceMusicDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
