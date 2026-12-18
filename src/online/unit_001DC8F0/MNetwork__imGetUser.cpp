#include "types.h"

struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct Str { char *p; char pad[0xC]; };
struct S00659988 { const char *name; };
struct Obj { char pad[0x1CC]; s32 f1CC; char name[1]; };

extern Rep D_00659FA8;
extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, s32) throw();
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void *func_002EEEB0(void *, s32, void *);
extern "C" void hArray__allocateHandle_002EFBF0(void *);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void RefHandle__destroy_00309378(void *, s32);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" s32 func_0057F260(const char *) throw();
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" char *func_005C2560(Rep *);
extern "C" void *func_005C2630(Str *, u32, u32, const char *, u32);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MNetwork__imGetUser(s32 *arg0, s32 arg1) {
    s32 buf0[4];
    Obj *buf10[4];
    Str s20;
    s32 buf30[4];
    s32 buf40[4];
    s32 buf50[4];
    Obj **p_s5;
    Str *p_s4;
    s32 *p_s2;
    s32 *p_s0;
    s32 *p_s0b;
    const char *nm;
    s32 h;
    s32 h2;
    s32 newVal;
    s32 oldVal;
    hArray__allocateHandle_002EFBF0(buf0);
    p_s5 = buf10;
    mNetwork__initHandleFromCast(p_s5, arg1);
    nm = (*p_s5)->name;
    p_s4 = &s20;
    {
        Rep *r = &D_00659FA8;
        char *d;
        if (r->sel != 0) {
            d = func_005C2560(r);
        } else {
            d = (char *)(r + 1);
            r->ref++;
        }
        p_s4->p = d;
    }
    func_005C2630(p_s4, 0, -1, nm, func_0057F260(nm));
    h = buf0[0];
    p_s0 = buf40;
    p_s2 = buf30;
    adhoc__boxInt(p_s0, (*p_s5)->f1CC);
    func_002EEEB0(p_s2, h, p_s0);
    RefHandle__destroy_00309378(p_s2, 2);
    HInt__dtor(p_s0, 2);
    p_s0b = buf50;
    h2 = buf0[0];
    hString__allocateHandle(p_s0b, p_s4);
    func_002EEEB0(p_s2, h2, p_s0b);
    RefHandle__destroy_00309378(p_s2, 2);
    hStringHandle__destroy(p_s0b, 2);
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
    str_release(p_s4);
    mNetworkHandle__destroy(p_s5, 2);
    hArrayHandle__destroy(buf0, 2);
}
