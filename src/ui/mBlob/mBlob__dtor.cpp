#include "gt4/mBlob.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void free(void *arg0);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mBlob__vtable;

extern "C" void mBlob__dtor(struct mBlob *self, s32 deleteFlags) {
    self->unk4_pvoid = &mBlob__vtable;
    if (self->unk14_pvoid != 0) {
        void *p = self->unk10_pvoid;
        self->unk10_pvoid = 0;
        free(p);
    }
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x18, 4, "RefCounter");
    }
}
