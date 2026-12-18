#include "types.h"

struct S {
    char pad0[0xC];
    s32 unkC;
};

extern "C" void func_005C1628(S *arg0);
extern char IpicArchive__vtable;

extern "C" void IpicArchive__dtor(S *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unkC = (s32)&IpicArchive__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
