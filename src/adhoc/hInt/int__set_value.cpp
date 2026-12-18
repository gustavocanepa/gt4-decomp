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
extern "C" void hInt__initHandleFromCast(void *);
extern "C" void adhoc__writeWordAt0x10_002FE258(s32, s32);
extern "C" void HInt__dtor(void *, s32);

extern "C" void int__set_value(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 v_s1;
    hInt__initHandleFromCast(buf0);
    v_s1 = buf0[0];
    adhoc__writeWordAt0x10_002FE258(v_s1, vcall_58((char *)(*(s32 *)(char *)arg3)));
    HInt__dtor(buf0, 0x2);
}
