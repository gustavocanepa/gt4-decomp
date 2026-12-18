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
};

struct S;
struct Obj;

extern Rep D_00659FA8;
extern char D_0068EE78[];

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" void mCarGarageHandle__destroy(void *arg0, int arg1);
extern "C" void mCarGarage__initHandleFromCast(void *arg0);
extern "C" Obj *gamedata__readWordAt0x14_00147D80(S *arg0);
extern "C" s32 race__passWordAt0x490AsSecondArg_00441248(Obj *arg0);
extern "C" const char *func_00445FF8(s32 arg0);

extern "C" void MCarGarage__getCatDisplacement(s32 *arg0) {
    S *buf[8];
    Str s;
    Str *ps;
    s32 newVal;
    s32 oldVal;
    Obj *o;
    const char *src;
    mCarGarage__initHandleFromCast(buf);
    o = gamedata__readWordAt0x14_00147D80(buf[0]);
    mCarGarageHandle__destroy(buf, 2);
    src = func_00445FF8(race__passWordAt0x490AsSecondArg_00441248(o));
    ps = &s;
    if (src == 0) {
        src = D_0068EE78;
    }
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
    hString__allocateHandle(buf, ps);
    if ((void *)arg0 != (void *)buf) {
        newVal = (s32)buf[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    hStringHandle__destroy(buf, 2);
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
}
