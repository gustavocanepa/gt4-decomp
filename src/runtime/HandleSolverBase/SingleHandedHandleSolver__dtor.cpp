#include "types.h"

struct S { char pad[0x4C]; void *unk4C; };

extern "C" void func_005C1628(struct S *arg0);
extern "C" char HandleSolverBase__vtable;

extern "C" void SingleHandedHandleSolver__dtor(struct S *self, s32 deleteFlags) {
    deleteFlags = deleteFlags & 1;
    self->unk4C = &HandleSolverBase__vtable;
    if (deleteFlags) {
        func_005C1628(self);
        return;
    }
}
