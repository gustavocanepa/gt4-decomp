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

struct VEntry_270 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_270 { char pad0[4]; VEntry_270 *vtbl; };
static inline s32 vcall_270(char *o) {
    VEntry_270 *e = &((VObj_270 *)o)->vtbl[78];
    return e->fn(o + e->delta);
}
extern Rep D_00659FA8;
extern "C" void mNetConf__initHandleFromCast(void *);
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(s32);
extern "C" void func_005C2630(void *, s32, s32, s32, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mNetConfHandle__destroy(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MNetConf__get_auth_password(s32 *arg0) {
    s32 buf0[4];
    s32 buf1[4];
    Str s2;
    Str *p_s3;
    s32 v_s0;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    mNetConf__initHandleFromCast(buf0);
    p_s3 = &s2;
    v_s0 = vcall_270((char *)buf0[0]);
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        p_s3->p = d;
    }
    func_005C2630(p_s3, 0, -0x1, v_s0, func_0057F260(v_s0));
    p_s1 = buf1;
    hString__allocateHandle(p_s1, p_s3);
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
    hStringHandle__destroy(p_s1, 0x2);
    str_release(p_s3);
    mNetConfHandle__destroy(buf0, 0x2);
}
