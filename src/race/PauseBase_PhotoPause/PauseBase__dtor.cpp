#include "types.h"

struct S { char pad[0x8]; void *unk8; };

extern void func_005C1628(S *);
extern char PauseBase__vtable;

void PauseBase__dtor(S *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk8 = &PauseBase__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
