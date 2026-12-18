#include "gt4/RaceNetSinglePlayerInformation.h"
typedef int s32;

extern "C" void RaceSinglePlayerInformation__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceNetSinglePlayerInformation__vtable;

extern "C" void RaceNetSinglePlayerInformation__dtor(struct RaceNetSinglePlayerInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceNetSinglePlayerInformation__vtable;
    RaceSinglePlayerInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
