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
extern "C" void func_001F60A0(void *, s32, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mNetworkHandle__destroy(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MNetwork__accountID2AccountName(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    Str s1;
    s32 buf2[4];
    s32 *p_s4;
    Str *p_s3;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        p_s4 = buf2;
        p_s3 = &s1;
        mNetwork__initHandleFromCast(p_s4);
        v_s0 = *p_s4;
        func_001F60A0(p_s3, v_s0, vcall_58((char *)(*(s32 *)(char *)arg3)));
        hString__allocateHandle(buf0, p_s3);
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
        hStringHandle__destroy(buf0, 0x2);
        str_release(p_s3);
        mNetworkHandle__destroy(p_s4, 0x2);
    }
}
