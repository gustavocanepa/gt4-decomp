#include "gt4/mRandom.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_002CBDD0(s32);
extern "C" void hObject__dtor(void *, s32);

extern void *mRandom__vtable;

extern "C" void mRandom__dtor(struct mRandom *self, s32 deleteFlags) {
    self->unk4 = &mRandom__vtable;
    func_002CBDD0(1);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x10, 4, "RefCounter");
    }
}
