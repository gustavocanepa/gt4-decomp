#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct S00659988 {
    const char *name;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct Obj {
    char pad[0x10];
    s32 p10;
};

struct OHandle {
    Obj *p;
    char pad[0xC];
};

struct Handle {
    void *p;
    char pad[0xC];
};

extern Rep D_00659FA8;

extern "C" void mLicenseRecordUnitHandle__destroy(void *arg0, int arg1);
extern "C" void *mLicenseRecordUnit__initHandleFromCast(void *arg0, void *arg1);
extern "C" void HInt__dtor(void *arg0, int arg1);
extern "C" void hInt__initHandleFromCast(void *arg0, void *arg1);
extern "C" int adhoc__readWordAt0x10_002FE250(void *arg0);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" const char *func_004322C8(s32 arg0, s32 arg1);
extern "C" void func_00432328(s32 arg0, char *buf, s32 arg2, s32 arg3);
extern "C" s32 func_0057F260(const char *s);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *r);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);

extern "C" void MLicenseRecordUnit__getPassCode(s32 *arg0, void *arg1, s32 arg2, char *arg3) {
    OHandle tmp;
    union {
        Handle h2;
        s32 arr1[4];
    } u;
    char buf[0x10];
    s32 buf0[4];
    Str s;
    Str s2;
    Str *ps;
    s32 newVal;
    s32 oldVal;
    s32 *pb;
    s32 v = 0;

    if (arg2 > 0) {
        hInt__initHandleFromCast(&tmp, arg3);
        v = adhoc__readWordAt0x10_002FE250(tmp.p);
        HInt__dtor(&tmp, 2);
    }
    mLicenseRecordUnit__initHandleFromCast(&tmp, arg1);
    if (arg2 >= 2) {
        Handle *ph2 = &u.h2;
        s32 p10;
        s32 r;
        hInt__initHandleFromCast(ph2, arg3 + 4);
        p10 = tmp.p->p10;
        r = adhoc__readWordAt0x10_002FE250(ph2->p);
        func_00432328(p10, buf, v, r);
        {
            Rep *rep = &D_00659FA8;
            char *d;
            ps = &s;
            if (rep->sel != 0) {
                d = func_005C2560(rep);
            } else {
                d = (char *)(rep + 1);
                rep->ref++;
            }
            ps->p = d;
        }
        func_005C2630(ps, 0, -1, buf, func_0057F260(buf));
        pb = buf0;
        hString__allocateHandle(pb, ps);
        if (arg0 != pb) {
            newVal = *pb;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        hStringHandle__destroy(pb, 2);
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        HInt__dtor(ph2, 2);
    } else {
        const char *src;
        ps = &s2;
        src = func_004322C8(tmp.p->p10, v);
        {
            Rep *rep = &D_00659FA8;
            char *d;
            if (rep->sel != 0) {
                d = func_005C2560(rep);
            } else {
                d = (char *)(rep + 1);
                rep->ref++;
            }
            ps->p = d;
        }
        func_005C2630(ps, 0, -1, src, func_0057F260(src));
        pb = u.arr1;
        hString__allocateHandle(pb, ps);
        if (arg0 != pb) {
            newVal = *pb;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        hStringHandle__destroy(pb, 2);
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    mLicenseRecordUnitHandle__destroy(&tmp, 2);
}
