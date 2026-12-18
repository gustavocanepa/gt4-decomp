#include "gt4/mLoggerControl.h"
typedef int s32;

extern void *mLoggerControl__vtable;
extern "C" void func_00574EE8(void *);
extern "C" void func_00578908(void *);
extern "C" void libstream__passZeroAsArg1_00578AF0(void *);
extern "C" void func_005C1628(void *);
extern "C" void func_00574DA8(void *, s32);
extern "C" void func_005760A8(void *, s32);
extern "C" void hObject__dtor(void *, s32);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

extern "C" void mLoggerControl__dtor(void *self, s32 deleteFlags) {
    ((struct mLoggerControl *)self)->unk4 = &mLoggerControl__vtable;
    ((struct mLoggerControl *)self)->unk2A0 = (void *)(0x1);
    func_00574EE8((char *)self + 0x48);
    func_00578908(((struct mLoggerControl *)self)->unk78);
    libstream__passZeroAsArg1_00578AF0(((struct mLoggerControl *)self)->unk78);
    func_005C1628(((struct mLoggerControl *)self)->unk2B4);
    func_00574DA8((char *)self + 0x48, 0x2);
    func_00574DA8((char *)self + 0x18, 0x2);
    func_005760A8((char *)self + 0x10, 0x2);
    hObject__dtor(self, 0x0);
    if ((deleteFlags & 0x1) != 0) {
        return adhoc__deallocateAligned(self, 0x310, 0x4, "RefCounter");
    }
}
