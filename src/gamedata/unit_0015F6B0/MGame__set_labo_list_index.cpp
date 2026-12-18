#include "types.h"

struct VEntry_166CC8 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_166CC8 { char pad0[4]; VEntry_166CC8 *vtbl; };
static inline s32 vcall_166CC8(char *o) {
    VEntry_166CC8 *e = &((VObj_166CC8 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mGame__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mGameHandle__destroy(void *arg0, s32 arg1);

extern "C" void MGame__set_labo_list_index(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    char *o;
    char *w;
    if (arg2 > 0) {
        mGame__initHandleFromCast(buf0, arg1);
        o = *arg3;
        w = (char *)*(s32 *)((char *)buf0[0] + 0x10) + 0x3A368;
        *(s32 *)(w + 0xA64) = vcall_166CC8(o);
        mGameHandle__destroy(buf0, 2);
    }
}
