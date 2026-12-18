#include "gt4/mData.h"
typedef int s32;

extern void *mData__vtable;
extern "C" void RefCounter__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mData__dtor(struct mData *self, s32 deleteFlags) {
    self->unk4 = &mData__vtable;
    RefCounter__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x8, 0x4, "RefCounter");
    }
}
