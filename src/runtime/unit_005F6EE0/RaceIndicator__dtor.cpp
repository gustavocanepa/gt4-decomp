#include "gt4/RaceIndicator.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceIndicator__vtable;

extern "C" void RaceIndicator__dtor(struct RaceIndicator *self, int deleteFlags) {
    self->unk14 = &RaceIndicator__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
