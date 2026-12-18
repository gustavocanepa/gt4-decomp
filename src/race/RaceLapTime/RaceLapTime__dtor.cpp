#include "types.h"

struct S {
    char pad0[0xFB4];
    s32 unkFB4;
};

extern "C" void func_005C1628(s32 arg0);
extern char RaceLapTime__vtable;

extern "C" void RaceLapTime__dtor(S *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unkFB4 = (s32)&RaceLapTime__vtable;
    if (deleteFlags)
    {
        func_005C1628((s32)self);
        return;
    }
}
