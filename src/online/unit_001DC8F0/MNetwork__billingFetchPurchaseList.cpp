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
extern "C" void mNetwork__initHandleFromCast(void *);
extern "C" s32 func_001F96F0(s32, s32, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mNetworkHandle__destroy(void *, s32);

struct MNetwork__billingFetchPurchaseList_arg3 {
    char pad0[0x4];
    s32 unk4;
};

extern "C" void MNetwork__billingFetchPurchaseList(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 *p_s4;
    s32 v_s1;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 0x2) {
        p_s4 = buf1;
        mNetwork__initHandleFromCast(p_s4);
        v_s1 = *p_s4;
        v_s0 = vcall_58((char *)(*(s32 *)(char *)arg3));
        adhoc__boxInt(buf0, func_001F96F0(v_s1, v_s0, vcall_58((char *)(((struct MNetwork__billingFetchPurchaseList_arg3 *)arg3)->unk4))) != 0);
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
        mNetworkHandle__destroy(p_s4, 0x2);
    }
}
