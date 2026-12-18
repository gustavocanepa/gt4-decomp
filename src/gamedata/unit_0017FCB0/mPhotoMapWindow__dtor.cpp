#include "gt4/mPhotoMapWindow.h"
typedef int s32;

extern "C" void hFunctionObjectHandle__destroy(void *arg0, s32 arg1);
extern "C" void mBox__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mPhotoMapWindow__vtable;

extern "C" void mPhotoMapWindow__dtor(void *self, s32 deleteFlags) {
    ((struct mPhotoMapWindow *)self)->unk4 = &mPhotoMapWindow__vtable;
    hFunctionObjectHandle__destroy((char *)self + 0xE4, 2);
    mBox__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x164, 4, "RefCounter");
    }
}
