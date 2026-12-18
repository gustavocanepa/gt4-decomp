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
extern char D_00690BD0[];

extern "C" void mLicenseRecordUnitHandle__destroy(void *arg0, s32 arg1);
extern "C" void mLicenseRecordUnit__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *arg0);
extern "C" void hStringHandle__destroy(void *arg0, s32 arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);
extern "C" s32 func_00431C38(s32 arg0);
extern "C" s32 func_00432298(s32 arg0, s32 arg1);
extern "C" s32 func_0057F260(void *s);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *r);
extern "C" void *func_005C2630(void *s, s32 pos, s32 n1, const char *s2, s32 n2);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MLicenseRecordUnit__getResult(s32 *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    s32 buf2[4];
    Str s3;
    Str *p_s3;
    s32 *p_s1;
    s32 v;
    s32 newVal;
    s32 oldVal;

    v = 0;
    if (arg2 > 0) {
        hInt__initHandleFromCast(buf0, arg3);
        v = adhoc__readWordAt0x10_002FE250((void *)buf0[0]);
        HInt__dtor(buf0, 2);
    }
    mLicenseRecordUnit__initHandleFromCast(buf0, arg1);
    v = func_00431C38(func_00432298(*(s32 *)((char *)buf0[0] + 0x10), v));
    if (v == 0) {
        v = (s32)D_00690BD0;
    }
    p_s3 = &s3;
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
    func_005C2630(p_s3, 0, -1, (const char *)v, func_0057F260((void *)v));
    p_s1 = buf2;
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
    mLicenseRecordUnitHandle__destroy(buf0, 2);
}
