#include "gt4/mComm.h"
typedef int s32;

extern void *mComm__vtable;
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mComm__dtor(struct mComm *self, s32 deleteFlags) {
    self->unk4_pvoid = &mComm__vtable;
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x24, 0x4, "RefCounter");
    }
}
