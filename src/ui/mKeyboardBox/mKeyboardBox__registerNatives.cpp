/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * UI component setup and event binding for mKeyboardBox.
 * Initializes the component descriptor and registers virtual method handlers.
 */
#define GT4_DECLS
#include "gt4/hObject.h"
typedef int s32;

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

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, Str *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

extern Rep D_00659FA8;

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void adhoc__writeWordAt0x2C(Obj *arg0, s32 arg1);
extern "C" int mComposite__GetClassID(void);
extern "C" void func_002F3818(Obj *arg0, Str *arg1, void (*arg2)(void));
extern "C" void func_00306780(Obj *arg0, void *arg1, void (*arg2)(void));
extern char D_0069BCD0[];
extern char D_0069BCE0[];
extern char HSymbol__special_new_002AC5F8[];
extern "C" void MKeyboardBox__script_new(void);
extern "C" void MKeyboardBox__bind(void);

extern "C" void mKeyboardBox__registerNatives(Obj *arg0) {
    Str s;
    {
        Str *ps = &s;
        const char *src = D_0069BCD0;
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
        {
            VEntry *e = (VEntry *)(arg0->vtbl + 0x190);
            e->fn((char *)arg0 + e->delta, &s);
        }
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    adhoc__writeWordAt0x2C(arg0, mComposite__GetClassID());
    func_00306780(arg0, HSymbol__special_new_002AC5F8, MKeyboardBox__script_new);
    {
        Str *ps = &s;
        const char *src = D_0069BCE0;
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
        func_002F3818(arg0, &s, MKeyboardBox__bind);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
}
