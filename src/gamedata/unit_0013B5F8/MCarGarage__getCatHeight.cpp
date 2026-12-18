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

struct Handle {
    void *p;
    char pad[0xC];
};

struct Obj;

extern Rep D_00659FA8;

extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0, void *arg1);
extern "C" Obj *gamedata__readWordAt0x14_00147D80(void *arg0);
extern "C" s32 race__passWordAt0x490AsSecondArg_00441248(Obj *arg0);
extern "C" s32 func_00446068(s32 arg0);
extern "C" s32 func_00445DC0(s32 arg0);
extern "C" void func_0057DA20(char *arg0, const char *arg1, ...);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MCarGarage__getCatHeight(void **arg0, void *arg1) {
    Handle h;
    Obj *o;
    s32 n;
    mCarGarage__initHandleFromCast(&h, arg1);
    o = gamedata__readWordAt0x14_00147D80(h.p);
    mCarGarageHandle__destroy(&h, 2);
    n = func_00446068(race__passWordAt0x490AsSecondArg_00441248(o));
    if (n == -1) {
        n = func_00445DC0(race__passWordAt0x490AsSecondArg_00441248(o));
    }
    char buf[64] = "-";
    s32 spare[4];
    if (n != 0) {
        func_0057DA20(buf, "%d", n);
    }
    {
        Str s;
        Str *ps;
        Rep *r = &D_00659FA8;
        char *d;
        ps = &s;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        ps->p = d;
        func_005C2630(ps, 0, -1, buf, func_0057F260(buf));
        hString__allocateHandle(&h, ps);
        if ((void *)arg0 != (void *)&h) {
            void *p = h.p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        hStringHandle__destroy(&h, 2);
        str_release(ps);
    }
}
