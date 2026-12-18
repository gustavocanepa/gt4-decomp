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

struct VEntry_1D0 { s16 delta; s16 index; s32 (*fn)(void *, void *); };
struct VObj_1D0 { char pad0[4]; VEntry_1D0 *vtbl; };
static inline s32 vcall_1D0(char *o, void *arg) {
    VEntry_1D0 *e = &((VObj_1D0 *)o)->vtbl[58];
    return e->fn(o + e->delta, arg);
}

extern "C" void mRenderContextHandle__destroy(void *, s32);
extern "C" void mRenderContext__initHandleFromCast(void *, void *);
extern "C" void HInt__dtor(void *, s32);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MRenderContext__existGpbBinary(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    Str s1;
    Str *p_s1;
    char *s0;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mRenderContext__initHandleFromCast(buf0, arg1);
        s0 = *(char **)((char *)buf0[0] + 0x10);
        mRenderContextHandle__destroy(buf0, 2);
        p_s1 = &s1;
        vcall_18_ret((char *)p_s1, (char *)(*(s32 *)(char *)arg3));
        {
            s32 res = vcall_1D0(s0, p_s1);
            adhoc__boxInt(buf0, res != 0);
        }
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
        HInt__dtor(buf0, 2);
        str_release(p_s1);
    }
}
