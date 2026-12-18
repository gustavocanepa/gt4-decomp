#include "types.h"

extern char D_00698BB0[];

extern "C" void mFunctionEventHandle__destroy(void *arg0, s32 arg1);
extern "C" void func_0020D738(void *arg0, void *arg1, s32 arg2, s32 arg3, void *arg4);
extern "C" void ui__forwardWordAt0x10_002319A0(s32 arg0, void *arg1);
extern "C" void mSoundHandle__destroy(void *arg0, s32 arg1);
extern "C" void ui__forwardSecondArgument(s32 arg0, char *arg1);
extern "C" void func_0023FB80(void *arg0);

extern "C" void func_00238978(char *arg0, s32 arg1) {
    s32 buf;
    if (*(s32 *)(arg0 + 0x104) == 0) {
        func_0023FB80(&buf);
        ui__forwardSecondArgument(buf, D_00698BB0);
        mSoundHandle__destroy(&buf, 2);
    }
    char *v = arg0 + 0xF8;
    if (*(s32 *)v != 0) {
        func_0020D738(&buf, v, 2, arg1, arg0);
        ui__forwardWordAt0x10_002319A0(arg1, &buf);
        mFunctionEventHandle__destroy(&buf, 2);
    }
}
