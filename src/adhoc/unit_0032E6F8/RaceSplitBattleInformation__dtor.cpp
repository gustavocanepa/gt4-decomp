#include "gt4/RaceSplitBattleInformation.h"
typedef int s32;

extern "C" void func_005F2940(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceSplitBattleInformation__vtable;

extern "C" void RaceSplitBattleInformation__dtor(struct RaceSplitBattleInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceSplitBattleInformation__vtable;
    func_005F2940(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
