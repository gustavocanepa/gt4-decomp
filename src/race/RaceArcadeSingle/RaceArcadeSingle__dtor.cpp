#include "gt4/RaceArcadeSingle.h"
extern "C" void RaceArcade__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceArcadeSingle__vtable;

extern "C" void RaceArcadeSingle__dtor(struct RaceArcadeSingle *self, int deleteFlags) {
    self->unk64 = &RaceArcadeSingle__vtable;
    RaceArcade__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
