#include "gt4/mData.h"
typedef int s32;

extern void *mData__vtable;
extern "C" void RefCounter__dtor(void *, s32);
extern "C" void func_00326798(void *, s32, s32, const char *);

extern "C" void mData__dtor(struct mData *self, s32 deleteFlags) {
    self->unk4 = &mData__vtable;
    RefCounter__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return func_00326798(self, 0x8, 0x4, "RefCounter");
    }
}
