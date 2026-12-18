#include "types.h"

struct S { char pad[0x8]; void *unk8; };

extern void func_005C1628(S *);
extern char VehicleModel__vtable;

void VehicleModel__dtor(S *self, s32 deleteFlags)
{
    deleteFlags = deleteFlags & 1;
    self->unk8 = &VehicleModel__vtable;
    if (deleteFlags)
    {
        func_005C1628(self);
        return;
    }
}
