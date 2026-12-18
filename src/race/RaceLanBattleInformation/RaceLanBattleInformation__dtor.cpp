#include "gt4/RaceLanBattleInformation.h"
typedef int s32;

extern "C" void func_005F3118(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceLanBattleInformation__vtable;

extern "C" void RaceLanBattleInformation__dtor(struct RaceLanBattleInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceLanBattleInformation__vtable;
    func_005F3118(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
