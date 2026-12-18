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

extern "C" void func_0030BA08(void *);
extern "C" void mWidget__initHandleFromCast(void *, void *);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void func_002632D0(s32, void *);
extern "C" void mWidgetHandle__copyRetained(void *, void *);
extern "C" void mWidgetHandle__destroy(void *, s32);

extern "C" void * func_00263368(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s0;
    p_s0 = buf2;
    func_0030BA08(p_s0);
    mWidget__initHandleFromCast(buf0, p_s0);
    RefHandle__destroy_00309378(p_s0, 0x2);
    func_002632D0(buf0[0], arg1);
    mWidgetHandle__copyRetained(arg0, buf0);
    mWidgetHandle__destroy(buf0, 0x2);
    return arg0;
}
