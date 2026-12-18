#include "gt4/mModelSetPS2.h"
typedef int s32;

extern "C" void free(void *arg0);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void mModelSet__dtor(void *, s32);

extern void *mModelSetPS2__vtable;

extern "C" void mModelSetPS2__dtor(struct mModelSetPS2 *self, s32 deleteFlags) {
    self->unk4 = &mModelSetPS2__vtable;
    if (self->unkC_pvoid != 0) {
        free(self->unk8_pvoid);
    }
    mModelSet__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
