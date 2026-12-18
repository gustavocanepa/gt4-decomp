#include "gt4/mImagePS2.h"
typedef int s32;

extern "C" void free(void *arg0);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void mImage__dtor(void *, s32);

extern void *mImagePS2__vtable;

extern "C" void mImagePS2__dtor(struct mImagePS2 *self, s32 deleteFlags) {
    self->unk4 = &mImagePS2__vtable;
    if (self->unk20 != 0) {
        void *p = self->unk14_pvoid;
        self->unk14_pvoid = 0;
        free(p);
    }
    mImage__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x24, 4, "RefCounter");
    }
}
