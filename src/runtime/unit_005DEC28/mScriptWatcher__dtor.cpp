#include "gt4/mScriptWatcher.h"
typedef int s32;

extern "C" void func_002F9B38(void *arg0, s32 arg1);
extern "C" void mWatcher__dtor(void *arg0, s32 arg1);
extern "C" void func_00326798(void *arg0, s32 arg1, s32 arg2, const char *arg3);

extern void *mScriptWatcher__vtable;

extern "C" void mScriptWatcher__dtor(void *self, s32 deleteFlags) {
    ((struct mScriptWatcher *)self)->unk4_pvoid = &mScriptWatcher__vtable;
    func_002F9B38((char *)self + 0x20, 2);
    mWatcher__dtor(self, 0);
    if (deleteFlags & 1) {
        return func_00326798(self, 0x28, 4, "RefCounter");
    }
}
