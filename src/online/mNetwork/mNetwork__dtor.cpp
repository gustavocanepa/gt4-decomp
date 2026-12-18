#include "gt4/mNetwork.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void func_00227128(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mNetwork__vtable;

extern "C" void mNetwork__dtor(void *self, s32 deleteFlags) {
    ((struct mNetwork *)self)->unk4 = &mNetwork__vtable;
    func_00227128((char *)self + 0x1C4, 2);
    func_00227128((char *)self + 0x1C0, 2);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x1FC, 4, "RefCounter");
    }
}
