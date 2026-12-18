#include "gt4/mSound.h"
typedef int s32;

extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);
extern "C" void func_0023F890(void *);
extern "C" void func_002C2878(void *, s32);
extern "C" void hObject__dtor(void *, s32);

extern void *mSound__vtable;

extern "C" void mSound__dtor(void *self, s32 deleteFlags) {
    ((struct mSound *)self)->unk4 = &mSound__vtable;
    func_0023F890(self);
    func_002C2878((char *)self + 0x14, 2);
    func_002C2878((char *)self + 0x10, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x18, 4, "RefCounter");
    }
}
