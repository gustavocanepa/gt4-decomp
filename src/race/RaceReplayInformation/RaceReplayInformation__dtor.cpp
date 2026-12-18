#include "gt4/RaceReplayInformation.h"
typedef int s32;

extern "C" void RaceInformation__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceReplayInformation__vtable;

extern "C" void RaceReplayInformation__dtor(struct RaceReplayInformation *self, s32 deleteFlags) {
    self->unk12C = &RaceReplayInformation__vtable;
    RaceInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
