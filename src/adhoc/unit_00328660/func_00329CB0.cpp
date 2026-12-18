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

struct Tmp {
    s32 field0;
    char pad[0xC];
};

struct Handle16 {
    void *p;
    char pad[0xC];
};

struct VObj {
    char pad0[4];
    char *vtbl;
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, Handle16 *, s32, s32);
};

extern Rep D_00659FA8;

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" bool func_003166F8(Str *s);
extern "C" s32 HSymID__GetID(Str *s);
extern "C" void func_002ECDE0(Tmp *arg0);
extern "C" void RefHandle__initEmpty_002FA120(Handle16 *arg0);
extern "C" void RefHandle__destroy_002EA590(Tmp *arg0, s32 arg1);
extern "C" s32 adhoc__adjustArg1By0x3CToRefHandle_copyRetained(Handle16 *arg0, s32 arg1);
extern "C" void func_002FE2E0(Handle16 *arg0);
extern "C" void func_003069F8(void *obj, Handle16 *h, s32 *val);
extern "C" void hModuleHandle__destroy(Handle16 *arg0, s32 arg1);
extern "C" void HInt__dtor(Handle16 *arg0, s32 arg1);
extern "C" void hFunctionObjectHandle__destroy(Handle16 *arg0, s32 arg1);
extern "C" s32 adhoc__readWordAt0x10_002FE250(void *arg0);

extern "C" s32 func_00329CB0(s32 *arg0, const char *arg1, s32 arg2, s32 arg3) {
    union {
        Str s;
        Tmp tmp;
    } u;
    Handle16 h1;
    Handle16 h2;
    s32 val;
    Str s2;
    bool miss;

    {
        Str *ps = &u.s;
        const char *src = arg1;
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        ps->p = d;
        func_005C2630(ps, 0, -1, src, func_0057F260(src));
        miss = !func_003166F8(&u.s);
        {
            Rep *q = (Rep *)(u.s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    if (miss) {
        return 0;
    }
    {
        Handle16 *ph1;
        Handle16 *ph2;
        void *obj;
        func_002ECDE0(&u.tmp);
        ph1 = &h1;
        RefHandle__initEmpty_002FA120(ph1);
        ph2 = &h2;
        adhoc__adjustArg1By0x3CToRefHandle_copyRetained(ph2, u.tmp.field0);
        obj = ph2->p;
        {
            Str *ps = &s2;
            s32 *pv = &val;
            const char *src = arg1;
            Rep *r = &D_00659FA8;
            char *d;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            ps->p = d;
            func_005C2630(ps, 0, -1, src, func_0057F260(src));
            *pv = HSymID__GetID(ps);
            func_003069F8(obj, ph1, pv);
            {
                Rep *q = (Rep *)(ps->p - 0x10);
                if (--q->ref == 0) {
                    s32 cap = q->cap + 0x10;
                    adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
                }
            }
        }
        hModuleHandle__destroy(ph2, 2);
        if (ph1->p != 0) {
            VObj *o;
            VEntry *e;
            func_002FE2E0(ph2);
            o = (VObj *)ph1->p;
            e = (VEntry *)(o->vtbl + 0xA8);
            e->fn((char *)o + e->delta, ph2, arg2, arg3);
            if (ph2->p != 0) {
                *arg0 = adhoc__readWordAt0x10_002FE250(ph2->p);
                HInt__dtor(ph2, 2);
                hFunctionObjectHandle__destroy(ph1, 2);
                RefHandle__destroy_002EA590(&u.tmp, 2);
                return 1;
            }
            HInt__dtor(ph2, 2);
        }
        hFunctionObjectHandle__destroy(ph1, 2);
        RefHandle__destroy_002EA590(&u.tmp, 2);
        return 0;
    }
}
