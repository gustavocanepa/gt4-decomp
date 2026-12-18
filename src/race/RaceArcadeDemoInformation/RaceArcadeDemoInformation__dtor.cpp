#include "gt4/RaceArcadeDemoInformation.h"
typedef int s32;

extern "C" void RaceArcadeInformation__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceArcadeDemoInformation__vtable;

extern "C" void RaceArcadeDemoInformation__dtor(struct RaceArcadeDemoInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceArcadeDemoInformation__vtable;
    RaceArcadeInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
