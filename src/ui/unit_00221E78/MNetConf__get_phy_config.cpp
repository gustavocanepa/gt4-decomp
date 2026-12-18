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

struct VEntry_280 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_280 { char pad0[4]; VEntry_280 *vtbl; };
static inline s32 vcall_280(char *o) {
    VEntry_280 *e = &((VObj_280 *)o)->vtbl[80];
    return e->fn(o + e->delta);
}
extern "C" void mNetConf__initHandleFromCast(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mNetConfHandle__destroy(void *, s32);

extern "C" void MNetConf__get_phy_config(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 newVal;
    s32 oldVal;
    p_s2 = buf1;
    mNetConf__initHandleFromCast(p_s2);
    adhoc__boxInt(buf0, vcall_280((char *)*p_s2));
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
    mNetConfHandle__destroy(p_s2, 0x2);
}
