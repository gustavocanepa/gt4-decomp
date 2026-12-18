#include "gt4/RaceTrainingInformation.h"
typedef int s32;

extern "C" void RaceSinglePlayerInformation__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceTrainingInformation__vtable;

extern "C" void RaceTrainingInformation__dtor(struct RaceTrainingInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceTrainingInformation__vtable;
    RaceSinglePlayerInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
