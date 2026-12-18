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

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}
extern "C" void mOptionMenu__initHandleFromCast(void *);
extern "C" void func_002C9AF8(void *, s32, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mWidgetHandle__destroy(void *, s32);
extern "C" void mOptionMenuHandle__destroy(void *, s32);
extern "C" void func_002C9AA0(void *, s32);

extern "C" void MOptionMenu__getItem(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    s32 *p_s3;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    s32 *p_s2;
    if (arg2 > 0) {
        p_s3 = buf1;
        mOptionMenu__initHandleFromCast(p_s3);
        v_s0 = *p_s3;
        func_002C9AF8(buf0, v_s0, vcall_58((char *)*(s32 *)arg3));
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mWidgetHandle__destroy(buf0, 0x2);
        mOptionMenuHandle__destroy(p_s3, 0x2);
    } else {
        p_s2 = buf2;
        mOptionMenu__initHandleFromCast(p_s2);
        func_002C9AA0(buf0, *p_s2);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mWidgetHandle__destroy(buf0, 0x2);
        mOptionMenuHandle__destroy(p_s2, 0x2);
    }
}
