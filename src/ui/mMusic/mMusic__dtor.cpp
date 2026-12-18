#include "gt4/mMusic.h"
typedef int s32;

extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_002C3BA0(void *);
extern "C" void hObject__dtor(void *, s32);

extern void *mMusic__vtable;

extern "C" void mMusic__dtor(struct mMusic *self, s32 deleteFlags) {
    self->unk4 = &mMusic__vtable;
    func_002C3BA0(self);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x24, 4, "RefCounter");
    }
}
