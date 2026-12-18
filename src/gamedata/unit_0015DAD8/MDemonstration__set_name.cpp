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

extern "C" void mDemonstration__initHandleFromCast(void *);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" s32 func_00314AD8(s32);
extern "C" void race__adjustArg0By0x4_00434728(s32, s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" void mDemonstrationHandle__destroy(void *, s32);

extern "C" void MDemonstration__set_name(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 v_s1;
    if (arg2 > 0) {
        mDemonstration__initHandleFromCast(buf0);
        p_s0 = buf1;
        hString__initHandleFromCast(p_s0, arg3);
        v_s1 = *(s32 *)((char *)buf0[0] + 0x10);
        race__adjustArg0By0x4_00434728(v_s1, func_00314AD8(*p_s0));
        hStringHandle__destroy(p_s0, 0x2);
        mDemonstrationHandle__destroy(buf0, 0x2);
    }
}
