#include "gt4/mLocalDefine.h"
typedef int s32;

extern "C" void mDefine__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mLocalDefine__vtable;

extern "C" void mLocalDefine__dtor(struct mLocalDefine *self, s32 deleteFlags) {
    self->unk4 = &mLocalDefine__vtable;
    mDefine__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0xC, 4, "RefCounter");
    }
}
