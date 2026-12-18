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

extern "C" void mManagerHandle__destroy(void *arg0, int arg1);
extern "C" void mManager__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_00213028(void *arg0, s32 arg1, void *arg2);
extern "C" void mWidgetHandle__destroy(void *arg0, int arg1);
extern "C" void RefHandle__destroy_00309378(void *arg0, s32 arg1);
extern "C" void RefHandle__initEmpty_0030BB18(void *a0);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MManager__getPrototype(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    Str s2;
    Str *p_s3;
    s32 *p_s2;
    s32 v_s0;
    s32 newVal;
    s32 oldVal;
    if (arg2 == 0x1) {
        mManager__initHandleFromCast(buf0, arg1);
        p_s3 = &s2;
        v_s0 = buf0[0];
        p_s2 = buf1;
        vcall_18_ret((char *)p_s3, (char *)(*(s32 *)(char *)arg3));
        func_00213028(p_s2, v_s0, p_s3);
        if (arg0 != p_s2) {
            newVal = *p_s2;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        mWidgetHandle__destroy(p_s2, 0x2);
        str_release(p_s3);
        mManagerHandle__destroy(buf0, 0x2);
        return;
    }
    RefHandle__initEmpty_0030BB18(buf0);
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
    RefHandle__destroy_00309378(buf0, 0x2);
}
