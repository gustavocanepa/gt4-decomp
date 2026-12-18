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
extern "C" void * mPhotoMapWindow__initHandleFromCast(void *);
extern "C" void * adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mPhotoMapWindowHandle__destroy(void *, s32);

struct func_00196340_v_s0 {
    char pad0[0x130];
    s32 unk130;
};

extern "C" void MPhotoMapWindow__get_whiteBalance(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    s32 v_s0;
    s32 t1;
    if (arg2 == 0) {
        mPhotoMapWindow__initHandleFromCast(buf0);
        p_s2 = buf1;
        adhoc__boxInt(p_s2, *(s32 *)((char *)buf0[0] + 0x130));
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s2, 0x2);
        mPhotoMapWindowHandle__destroy(buf0, 0x2);
    } else {
        if (arg2 == 1) {
            mPhotoMapWindow__initHandleFromCast(buf0);
            v_s0 = buf0[0];
            t1 = vcall_58((char *)(*(s32 *)(char *)arg3));
            ((struct func_00196340_v_s0 *)v_s0)->unk130 = t1;
            mPhotoMapWindowHandle__destroy(buf0, 0x2);
        }
    }
}
