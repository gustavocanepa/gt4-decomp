#include "gt4/RaceMessageDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceMessageDisplay__vtable;

extern "C" void RaceMessageDisplay__dtor(struct RaceMessageDisplay *self, int deleteFlags) {
    self->unk14 = &RaceMessageDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
