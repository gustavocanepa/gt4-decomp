#include "gt4/RaceCapacityMonitor.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceCapacityMonitor__vtable;

extern "C" void RaceCapacityMonitor__dtor(struct RaceCapacityMonitor *self, int deleteFlags) {
    self->unk14 = &RaceCapacityMonitor__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
