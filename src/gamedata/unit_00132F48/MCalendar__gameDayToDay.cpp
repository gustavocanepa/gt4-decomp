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
extern "C" s32 func_0042F4C8(void);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefHandle__initRetained_00309348(void *, s32 *);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void MCalendar__gameDayToDay(s32 *arg0, s32 arg1, char **arg2) {
    s32 buf0[4];
    s32 buf1[4];
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    if (arg1 > 0) {
        v_s0 = vcall_58((char *)(*(s32 *)(char *)arg2));
        adhoc__boxInt(buf0, v_s0 + func_0042F4C8());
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
        HInt__dtor(buf0, 0x2);
        return;
    }
    buf1[0] = 0;
    RefHandle__initRetained_00309348(buf0, buf1);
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
    RefHandle__destroy_00309378(buf0, 0x2);
}
