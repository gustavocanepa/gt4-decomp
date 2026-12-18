#include "gt4/mDnasInst.h"
typedef int s32;

extern "C" void hObject__dtor(void *arg0, s32 arg1);
extern "C" void func_0032EEC0(void *arg0);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mDnasInst__vtable;

extern "C" void mDnasInst__dtor(void *self, s32 deleteFlags) {
    ((struct mDnasInst *)self)->unk4 = &mDnasInst__vtable;
    func_0032EEC0((char *)self + 0x10);
    hObject__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x1C, 4, "RefCounter");
    }
}
