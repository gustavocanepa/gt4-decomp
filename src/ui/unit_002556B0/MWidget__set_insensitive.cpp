#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mWidget__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_00266200(s32 arg0, s32 arg1);
extern "C" void mWidgetHandle__destroy(void *arg0, s32 arg1);

extern "C" void MWidget__set_insensitive(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 v_s1;
    mWidget__initHandleFromCast(buf0, arg1);
    v_s1 = buf0[0];
    func_00266200(v_s1, vcall_58((char *)(*(s32 *)(char *)arg3)) != 0);
    mWidgetHandle__destroy(buf0, 0x2);
}
