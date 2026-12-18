#include "gt4/RaceLicenseBGM.h"
extern "C" void RaceBGMPS2__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *RaceLicenseBGM__vtable;

extern "C" void RaceLicenseBGM__dtor(struct RaceLicenseBGM *self, int deleteFlags) {
    self->unk4 = &RaceLicenseBGM__vtable;
    RaceBGMPS2__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
