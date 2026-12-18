#include "gt4/RaceBGMPS2.h"
typedef int s32;

extern void *RaceBGMPS2__vtable;
extern "C" void func_00547A88(void *, float);
extern "C" void RaceBGMBase__dtor(void *, s32);
extern "C" void func_005C1628(void *);

extern "C" void RaceBGMPS2__dtor(struct RaceBGMPS2 *self, s32 deleteFlags) {
    self->unk4 = &RaceBGMPS2__vtable;
    func_00547A88(self, 1.0000000298f);
    RaceBGMBase__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_005C1628(self);
    }
}
