#include "gt4/RaceNetRallyBattleInformation.h"
typedef int s32;

extern "C" void RaceNetSinglePlayerInformation__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceNetRallyBattleInformation__vtable;

extern "C" void RaceNetRallyBattleInformation__dtor(struct RaceNetRallyBattleInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceNetRallyBattleInformation__vtable;
    RaceNetSinglePlayerInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
