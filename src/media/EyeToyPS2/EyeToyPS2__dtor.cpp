#include "gt4/EyeToyPS2.h"
typedef int s32;

extern "C" void func_005C1628(struct EyeToyPS2 *arg0);
extern "C" char EyeToyPS2__vtable;

extern "C" void EyeToyPS2__dtor(struct EyeToyPS2 *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk298 = (s32)&EyeToyPS2__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
