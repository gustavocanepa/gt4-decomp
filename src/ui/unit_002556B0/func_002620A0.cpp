#include "types.h"

extern "C" void MVectorReader__initWordAt0x4AndPointerAt0x0(void *arg0);
extern "C" void func_0024DB78(void *arg0, s32 arg1);
extern "C" void MVectorReader__dtor(void *arg0, s32 arg1);

extern "C" void func_002620A0(s32 arg0) {
    char buf[8];
    MVectorReader__initWordAt0x4AndPointerAt0x0(buf);
    func_0024DB78(buf, arg0);
    MVectorReader__dtor(buf, 2);
}
