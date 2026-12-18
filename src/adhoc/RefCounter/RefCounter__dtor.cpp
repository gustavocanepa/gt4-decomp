#include "gt4/RefCounter.h"
typedef int s32;

extern "C" char RefCounter__vtable;
extern "C" char D_0069ECB8[];

extern "C" void adhoc__deallocateAligned(struct RefCounter *arg0, s32 arg1, s32 arg2, void *arg3);

extern "C" void RefCounter__dtor(struct RefCounter *self, s32 deleteFlags) {
    deleteFlags = deleteFlags & 1;
    self->unk4_pvoid = &RefCounter__vtable;
    if (deleteFlags) {
        adhoc__deallocateAligned(self, 8, 4, D_0069ECB8);
        return;
    }
}
