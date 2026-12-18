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

struct VEntry_18 { s16 delta; s16 index; void (*fn)(void *, void *); };
struct VObj_18 { char pad0[4]; VEntry_18 *vtbl; };
static inline void vcall_18_ret(void *ret, char *o) {
    VEntry_18 *e = &((VObj_18 *)o)->vtbl[3];
    e->fn(ret, o + e->delta);
}
extern "C" void mNetwork__initHandleFromCast(void *, void *);
extern "C" s32 func_001F5F58(s32, void *, void *);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void mNetworkHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MNetwork__accountUpdatePassword(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    Str s0;
    Str s1;
    s32 buf2[4];
    s32 buf3[4];
    Str *p_s4;
    s32 *p_s3;
    s32 *p_s1;
    s32 t1;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 0x2) {
        vcall_18_ret((char *)&s0, (char *)(*(s32 *)(char *)arg3));
        p_s4 = &s1;
        vcall_18_ret((char *)p_s4, (char *)(*(s32 *)(char *)arg3));
        p_s3 = buf3;
        mNetwork__initHandleFromCast(p_s3, arg1);
        t1 = func_001F5F58(*p_s3, &s0, p_s4);
        p_s1 = buf2;
        adhoc__boxInt(p_s1, t1 != 0);
        if (arg0 != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        HInt__dtor(p_s1, 0x2);
        mNetworkHandle__destroy(p_s3, 0x2);
        str_release(p_s4);
        str_release(&s0);
    }
}
