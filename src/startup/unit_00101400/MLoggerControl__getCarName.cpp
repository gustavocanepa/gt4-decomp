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

extern "C" void mLoggerControl__initHandleFromCast(void *);
extern "C" void hInt__initHandleFromCast(void *, void *);
extern "C" s32 adhoc__readWordAt0x10_002FE250(s32);
extern "C" void HInt__dtor(void *, s32);
extern "C" void func_00120238(void *, s32, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void mLoggerControlHandle__destroy(void *, s32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MLoggerControl__getCarName(s32 *arg0, void *arg1, s32 arg2, char **arg3) {
    s32 buf0[4];
    s32 buf1[4];
    Str s2;
    s32 *p_s1;
    s32 v_s0;
    Str *p_s3;
    s32 newVal;
    s32 oldVal;
    if (arg2 > 0) {
        mLoggerControl__initHandleFromCast(buf0);
        p_s1 = buf1;
        hInt__initHandleFromCast(p_s1, arg3);
        v_s0 = adhoc__readWordAt0x10_002FE250(*p_s1);
        HInt__dtor(p_s1, 0x2);
        p_s3 = &s2;
        func_00120238(p_s3, buf0[0], v_s0);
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
        mLoggerControlHandle__destroy(buf0, 0x2);
    }
}
