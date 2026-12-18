#include "gt4/RaceOdometer.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceOdometer__vtable;

extern "C" void RaceOdometer__dtor(struct RaceOdometer *self, int deleteFlags) {
    self->unk14_pvoid = &RaceOdometer__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
