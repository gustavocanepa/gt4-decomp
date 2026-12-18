#include "types.h"

struct S {
    char pad0[0xC];
    s32 unkC;
};

extern "C" void func_005C1628(S *arg0);
extern char CarDataBase__vtable;

extern "C" void CarDataBase__dtor(S *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unkC = (s32)&CarDataBase__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
