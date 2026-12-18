#include "types.h"

struct S0039A4F8 { char pad[0x1C]; void *unk1C; };

extern "C" void func_005C1628(struct S0039A4F8 *arg0);
extern "C" char GTSOUNDINSTRUMENT__vtable;

extern "C" void GTSOUNDINSTRUMENT__dtor(struct S0039A4F8 *self, s32 deleteFlags) {
    deleteFlags = deleteFlags & 1;
    self->unk1C = &GTSOUNDINSTRUMENT__vtable;
    if (deleteFlags) {
        func_005C1628(self);
        return;
    }
}
