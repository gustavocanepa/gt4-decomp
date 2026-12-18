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

struct Obj;

struct Handle {
    Obj *p;
    char pad[0xC];
};

extern Rep D_00659FA8;

extern "C" void mPhotoMapWindowHandle__destroy(void *arg0, int arg1);
extern "C" void mPhotoMapWindow__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 func_00192E90(Obj *arg0);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MPhotoMapWindow__get_operate_mode(s32 *arg0, void *arg1) {
    s32 buf0[8];
    Str s;
    Handle o;
    Handle *po = &o;
    Str *ps;
    s32 newVal;
    s32 oldVal;
    const char *src;
    Rep *r;
    char *d;

    ps = &s;
    mPhotoMapWindow__initHandleFromCast(po, arg1);
    src = (const char *)func_00192E90(po->p);
    r = &D_00659FA8;
    if (r->sel != 0) {
        d = func_005C2560(r);
    } else {
        d = (char *)(r + 1);
        r->ref++;
    }
    ps->p = d;
    func_005C2630(ps, 0, -1, src, func_0057F260(src));
    hString__allocateHandle(buf0, ps);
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
    hStringHandle__destroy(buf0, 2);
    {
        Rep *q = (Rep *)(ps->p - 0x10);
        if (--q->ref == 0) {
            s32 cap = q->cap + 0x10;
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
        }
    }
    mPhotoMapWindowHandle__destroy(po, 2);
}
