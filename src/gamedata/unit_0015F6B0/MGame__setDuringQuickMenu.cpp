#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mGame__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mGameHandle__destroy(void *arg0, s32 arg1);

extern "C" void MGame__setDuringQuickMenu(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    char *o;
    char *w;
    mGame__initHandleFromCast(buf0, arg1);
    o = *arg3;
    w = (char *)*(s32 *)((char *)buf0[0] + 0x10) + 0x3A368;
    *(s32 *)(w + 0xA5C) = vcall_58(o) != 0;
    mGameHandle__destroy(buf0, 2);
}
