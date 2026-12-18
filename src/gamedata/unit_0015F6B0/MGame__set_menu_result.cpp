#include "types.h"

struct Obj;

extern "C" void mGame__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" char *func_00314AD8(Obj *arg0);
extern "C" void race__adjustArg0By0xB4(s32 arg0, s32 arg1);
extern "C" void hStringHandle__destroy(void *arg0, s32 arg1);
extern "C" void mGameHandle__destroy(void *arg0, s32 arg1);

extern "C" void MGame__set_menu_result(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s1;
    s32 v_s0;
    if (arg2 > 0) {
        mGame__initHandleFromCast(buf0, arg1);
        p_s1 = buf1;
        hString__initHandleFromCast(p_s1, arg3);
        v_s0 = *(s32 *)((char *)buf0[0] + 0x10) + 0x3A368;
        race__adjustArg0By0xB4(v_s0, (s32)func_00314AD8((Obj *)*p_s1));
        hStringHandle__destroy(p_s1, 0x2);
        mGameHandle__destroy(buf0, 0x2);
    }
}
