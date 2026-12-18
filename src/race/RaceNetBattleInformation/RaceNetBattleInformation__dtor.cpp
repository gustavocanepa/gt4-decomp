#include "gt4/RaceNetBattleInformation.h"
typedef int s32;

extern "C" void func_005F3118(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceNetBattleInformation__vtable;

extern "C" void RaceNetBattleInformation__dtor(struct RaceNetBattleInformation *self, s32 deleteFlags) {
    self->unk12C = &RaceNetBattleInformation__vtable;
    func_005F3118(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
