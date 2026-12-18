#include "types.h"

extern "C" void ui__adjustArg1By0x30ToRefHandle_copyRetained(void *buf, void *arg1);
extern "C" void func_0026A848(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern "C" void mWindowContextHandle__destroy(void *buf, s32 arg1);
extern "C" void RefHandle__copyRetained_0021B5B8(void *buf, void *arg1);
extern "C" void func_00153FC8(s32 arg0, void *buf);
extern "C" void RefHandle__destroy_0021B5D0(void *arg0, s32 arg1);

struct ObjA {
    char pad[0x2A4];
    s32 unk2A4;
};

extern "C" void func_0013A4A8(ObjA *arg0, s32 arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p1 = buf1;

    ui__adjustArg1By0x30ToRefHandle_copyRetained(p1, arg0);
    func_0026A848(buf0, *p1, arg1, 1, 0, 1);
    mWindowContextHandle__destroy(p1, 2);
    if (buf0[0] != 0) {
        RefHandle__copyRetained_0021B5B8(p1, buf0);
        func_00153FC8(arg0->unk2A4, p1);
    }
    RefHandle__destroy_0021B5D0(buf0, 2);
}
