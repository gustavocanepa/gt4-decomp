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

extern Rep D_00659FA8;
extern char D_00698C00[];
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(void *);
extern "C" void func_005C2630(void *, s32, s32, void *, s32);
extern "C" void hArray__allocateHandle_002EFBF0(void *);
extern "C" void func_0023A538(void *, s32, s32, void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void mScriptEventHandle__destroy(void *, s32);
extern "C" void hArrayHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MScriptEvent__script_new(s32 *result) {
    s32 temporaryHandle[4];
    s32 buf1[4];
    s32 buf2[4];
    Str s3;
    s32 buf4[4];
    Str *p_s3;
    char *v_s0;
    s32 *p_s2;
    s32 newObject;
    s32 oldObject;
    p_s3 = &s3;
    v_s0 = (char *)&D_00698C00;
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
    p_s2 = buf4;
    hArray__allocateHandle_002EFBF0(p_s2);
    func_0023A538(temporaryHandle, 0, 0, p_s3, p_s2);
    if (result != temporaryHandle) {
        newObject = temporaryHandle[0];
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release(oldObject);
        }
        *result = newObject;
    }
    mScriptEventHandle__destroy(temporaryHandle, 0x2);
    hArrayHandle__destroy(p_s2, 0x2);
    str_release(p_s3);
}
