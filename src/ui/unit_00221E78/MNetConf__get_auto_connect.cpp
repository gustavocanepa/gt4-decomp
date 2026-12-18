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

struct VEntry_1e0 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_1e0 { char pad0[4]; VEntry_1e0 *vtbl; };
static inline s32 vcall_1e0(char *o) {
    VEntry_1e0 *e = &((VObj_1e0 *)o)->vtbl[60];
    return e->fn(o + e->delta);
}
extern "C" void mNetConf__initHandleFromCast(void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mNetConfHandle__destroy(void *, s32);

extern "C" void MNetConf__get_auto_connect(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s2;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    mNetConf__initHandleFromCast(buf0);
    t1 = vcall_1e0((char *)buf0[0]);
    p_s2 = buf1;
    adhoc__boxInt(p_s2, t1);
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
    mNetConfHandle__destroy(buf0, 0x2);
}
