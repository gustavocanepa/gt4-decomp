#include "gt4/RaceSimpleBarMeter.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceSimpleBarMeter__vtable;

extern "C" void RaceSimpleBarMeter__dtor(struct RaceSimpleBarMeter *self, int deleteFlags) {
    self->unk14 = &RaceSimpleBarMeter__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
