#include "gt4/mProgress.h"
typedef int s32;

extern void *mProgress__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mProgress__dtor(struct mProgress *self, s32 deleteFlags) {
    self->unk4 = &mProgress__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x2c, 0x4, "RefCounter");
    }
}
