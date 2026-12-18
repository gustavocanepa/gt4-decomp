#include "gt4/SimplePause.h"
typedef int s32;

extern "C" void PauseBase__dtor(void *arg0, void *arg1);
extern "C" void func_005C1628(void *arg0);

extern void *SimplePause__vtable;

extern "C" void SimplePause__dtor(struct SimplePause *self, s32 deleteFlags) {
    self->unk8_pvoid = &SimplePause__vtable;
    PauseBase__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_005C1628(self);
    }
}
