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
extern "C" void hArray__initHandleFromCast(void *, void *);
extern "C" void mHttp__initHandleFromCast(void *, void *);
extern "C" void func_001DA628(void *, s32, void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mDomNodeHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mHttpHandle__destroy(void *, s32);
extern "C" void hArrayHandle__destroy(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MHttp__postXml(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    s32 buf2[4];
    Str s3;
    s32 *p_s4;
    s32 *p_s3;
    s32 v_s0;
    Str *p_s1;
    s32 newVal;
    s32 oldVal;
    if (arg2 >= 0x2) {
        hArray__initHandleFromCast(buf0, (char *)arg3 + 0x4);
        p_s4 = buf2;
        p_s3 = buf1;
        mHttp__initHandleFromCast(p_s4, arg1);
        v_s0 = *p_s4;
        p_s1 = &s3;
        vcall_18_ret((char *)p_s1, (char *)(*(s32 *)(char *)arg3));
        func_001DA628(p_s3, v_s0, p_s1, buf0);
        if (arg0 != p_s3) {
            newVal = *p_s3;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mDomNodeHandle__destroy(p_s3, 0x2);
        str_release(p_s1);
        mHttpHandle__destroy(p_s4, 0x2);
        hArrayHandle__destroy(buf0, 0x2);
    }
}
