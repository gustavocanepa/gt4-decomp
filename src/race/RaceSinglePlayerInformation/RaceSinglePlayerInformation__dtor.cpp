#include "gt4/RaceSinglePlayerInformation.h"
typedef int s32;

extern void *RaceSinglePlayerInformation__vtable;
extern "C" void func_003D62A8(void *, s32);
extern "C" void RaceInformation__dtor(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void RaceSinglePlayerInformation__dtor(struct RaceSinglePlayerInformation *self, s32 deleteFlags)
{
    self->unk12C_pvoid = &RaceSinglePlayerInformation__vtable;
    func_003D62A8(&self->unk130, 2);
    RaceInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
