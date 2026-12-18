#include "gt4/mPhotoMapWindow.h"
typedef int s32;

extern "C" void func_002F9B38(void *arg0, s32 arg1);
extern "C" void mBox__dtor(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mPhotoMapWindow__vtable;

extern "C" void mPhotoMapWindow__dtor(void *self, s32 deleteFlags) {
    ((struct mPhotoMapWindow *)self)->unk4 = &mPhotoMapWindow__vtable;
    func_002F9B38((char *)self + 0xE4, 2);
    mBox__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x164, 4, "RefCounter");
    }
}
