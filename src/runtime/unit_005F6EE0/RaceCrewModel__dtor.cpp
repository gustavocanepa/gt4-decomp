#include "gt4/RaceCrewModel.h"
typedef int s32;

extern void *RaceCrewModel__vtable;
extern "C" void RaceDriverModel__dtor(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void RaceCrewModel__dtor(struct RaceCrewModel *self, s32 deleteFlags) {
    self->unk7DC_pvoid = &RaceCrewModel__vtable;
    RaceDriverModel__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
