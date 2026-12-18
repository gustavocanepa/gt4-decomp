#include "types.h"

struct S0021A728 { char pad[0x48]; void *unk48; };

extern "C" void func_005C1628(struct S0021A728 *arg0);
extern "C" char MModel__vtable;

extern "C" void MModel__dtor(struct S0021A728 *self, s32 deleteFlags) {
    deleteFlags = deleteFlags & 1;
    self->unk48 = &MModel__vtable;
    if (deleteFlags) {
        func_005C1628(self);
        return;
    }
}
