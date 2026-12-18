#include "types.h"

struct S001C4BA8 {
    char pad0[0x98C];
    s32 unk298;
};

extern "C" void func_005C1628(struct S001C4BA8 *arg0);
extern "C" char PGLXshapeBuilder__vtable;

extern "C" void PGLXshapeBuilder__dtor(struct S001C4BA8 *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk298 = (s32)&PGLXshapeBuilder__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
