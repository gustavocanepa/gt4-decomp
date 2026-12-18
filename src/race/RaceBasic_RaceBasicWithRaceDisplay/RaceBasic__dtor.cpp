#include "gt4/RaceBasic.h"
extern "C" void RacePS2Base__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceBasic__vtable;

extern "C" void RaceBasic__dtor(struct RaceBasic *self, int deleteFlags) {
    self->unk64 = &RaceBasic__vtable;
    RacePS2Base__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
