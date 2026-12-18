#include "gt4/RaceArcadeInformation.h"
typedef int s32;

extern "C" void RaceSinglePlayerInformation__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceArcadeInformation__vtable;

extern "C" void RaceArcadeInformation__dtor(struct RaceArcadeInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceArcadeInformation__vtable;
    RaceSinglePlayerInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
