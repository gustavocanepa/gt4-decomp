#include "types.h"

struct S { void *unk0; };

extern void func_005C1628(S *);
extern char MReaderBase__vtable;

void MReaderBase__dtor(S *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk0 = &MReaderBase__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
