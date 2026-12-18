#include "gt4/RaceCarIconDisplay.h"
extern "C" void RaceDisplayObjectBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceCarIconDisplay__vtable;

extern "C" void RaceCarIconDisplay__dtor(struct RaceCarIconDisplay *self, int deleteFlags) {
    self->unk14_pvoid = &RaceCarIconDisplay__vtable;
    RaceDisplayObjectBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
