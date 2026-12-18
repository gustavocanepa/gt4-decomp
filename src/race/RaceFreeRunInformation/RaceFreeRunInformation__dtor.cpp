#include "gt4/RaceFreeRunInformation.h"
typedef int s32;

extern "C" void RaceSolitaireInformation__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceFreeRunInformation__vtable;

extern "C" void RaceFreeRunInformation__dtor(struct RaceFreeRunInformation *self, s32 deleteFlags) {
    self->unk12C_pvoid = &RaceFreeRunInformation__vtable;
    RaceSolitaireInformation__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
