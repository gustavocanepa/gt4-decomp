#include "gt4/mModelMotion.h"
typedef int s32;

extern "C" void mData__dtor(void *arg0, s32 arg1);
extern "C" void free(void *arg0);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mModelMotion__vtable;

extern "C" void mModelMotion__dtor(struct mModelMotion *self, s32 deleteFlags) {
    self->unk4 = &mModelMotion__vtable;
    if (self->unkC != 0) {
        void *p = self->unk8;
        self->unk8 = 0;
        free(p);
    }
    mData__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x24, 4, "RefCounter");
    }
}
