#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mNetwork__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mNetworkHandle__destroy(void *arg0, s32 arg1);

extern "C" void MNetwork__setLobbyMessageEnable(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 v_s1;
    mNetwork__initHandleFromCast(buf0, arg1);
    v_s1 = buf0[0];
    *(s32 *)((char *)v_s1 + 0x18) = vcall_58((char *)(*(s32 *)(char *)arg3)) != 0;
    mNetworkHandle__destroy(buf0, 2);
}
