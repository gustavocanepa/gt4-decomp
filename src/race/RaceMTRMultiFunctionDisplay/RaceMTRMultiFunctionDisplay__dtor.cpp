#include "gt4/RaceMTRMultiFunctionDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceMTRMultiFunctionDisplay__vtable;

extern "C" void RaceMTRMultiFunctionDisplay__dtor(struct RaceMTRMultiFunctionDisplay *self, int deleteFlags) {
    self->unk14_pvoid = &RaceMTRMultiFunctionDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
