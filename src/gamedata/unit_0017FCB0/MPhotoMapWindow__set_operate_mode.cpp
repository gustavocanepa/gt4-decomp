#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

extern "C" void mPhotoMapWindow__initHandleFromCast(void *);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" s32 func_00314AD8(s32);
extern "C" void func_00192EA8(s32, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void mPhotoMapWindowHandle__destroy(void *, s32);

extern "C" void MPhotoMapWindow__set_operate_mode(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s1;
    s32 v_s0;
    mPhotoMapWindow__initHandleFromCast(buf0);
    p_s1 = buf2;
    v_s0 = buf0[0];
    hString__initHandleFromCast(p_s1, arg3);
    func_00192EA8(v_s0, func_00314AD8(*p_s1));
    hStringHandle__destroy(p_s1, 0x2);
    mPhotoMapWindowHandle__destroy(buf0, 0x2);
}
