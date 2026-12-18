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

struct Obj16 {
    char pad[0x10];
};

extern Rep D_00659FA8;
extern char D_006925D8[];

extern "C" void mScriptEventHandle__destroy(void *, int);
extern "C" void func_0023A538(void *, void *, void *, void *, void *);
extern "C" void func_00250CE0(void *, void *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void *func_002EEEB0(void *, void *, void *);
extern "C" void hArray__allocateHandle_002EFBF0(void *);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 func_0057F260(const char *);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(void *);
extern "C" void *func_005C2630(void *, u32, u32, const char *, u32);

extern "C" void func_0019AA80(void *arg0, void *arg1, void *arg2, const char *arg3) {
    struct { void *p; char pad[0xC]; } h;
    Obj16 res;
    Obj16 a;
    Str s;
    Str s2;
    Obj16 *pr;
    const char *src;
    hArray__allocateHandle_002EFBF0(&h);
    pr = &res;
    {
        Str *ps = &s;
        void *hp = h.p;
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        ps->p = d;
        func_005C2630(ps, 0, -1, arg3, func_0057F260(arg3));
        Obj16 *pa = &a;
        hString__allocateHandle(pa, ps);
        func_002EEEB0(pr, hp, pa);
        RefHandle__destroy_00309378(pr, 2);
        hStringHandle__destroy(pa, 2);
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 size = q->cap + 0x10;
                adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s2;
        src = D_006925D8;
        {
            Rep *r = &D_00659FA8;
            char *d;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            ps->p = d;
        }
        func_005C2630(ps, 0, -1, src, func_0057F260(src));
        func_0023A538(pr, arg2, arg0, ps, &h);
        func_00250CE0(arg1, pr);
        mScriptEventHandle__destroy(pr, 2);
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 size = q->cap + 0x10;
                adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
            }
        }
    }
    hArrayHandle__destroy(&h, 2);
}
