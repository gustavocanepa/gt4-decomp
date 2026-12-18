#include "gt4/mScriptWatcher.h"
typedef int s32;

extern "C" void hFunctionObjectHandle__destroy(void *arg0, s32 arg1);
extern "C" void mWatcher__dtor(void *arg0, s32 arg1);
extern "C" void adhoc__deallocateAligned(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mScriptWatcher__vtable;

extern "C" void mScriptWatcher__dtor(void *self, s32 deleteFlags) {
    ((struct mScriptWatcher *)self)->unk4_pvoid = &mScriptWatcher__vtable;
    hFunctionObjectHandle__destroy((char *)self + 0x20, 2);
    mWatcher__dtor(self, 0);
    if (deleteFlags & 1) {
        return adhoc__deallocateAligned(self, 0x28, 4, "RefCounter");
    }
}
