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

struct VEntry_50 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_50 { char pad0[4]; VEntry_50 *vtbl; };
static inline s32 vcall_50(char *o) {
    VEntry_50 *e = &((VObj_50 *)o)->vtbl[10];
    return e->fn(o + e->delta);
}
extern "C" void hClassHandle__initRetained(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hClassHandle__destroy(void *, s32);

extern "C" void adhoc__get_class_id(s32 *arg0, void *arg1) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s0;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    p_s0 = buf1;
    t1 = vcall_50((char *)(*(s32 *)(char *)arg1));
    buf1[0] = t1;
    hClassHandle__initRetained(buf0, p_s0);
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
    hClassHandle__destroy(buf0, 0x2);
}
