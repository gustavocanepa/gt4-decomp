/* compiler: ee-gcc2.96-no-strict-aliasing */
/**
 * UI component setup and event binding for mScriptWatcher.
 * Initializes the component descriptor and registers virtual method handlers.
 */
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
extern "C" int mWatcher__GetClassID(void);
extern "C" void adhoc__writeWordAt0x2C(Obj *arg0, s32 arg1);

extern char HSymbol__special_new_002CEC80[];
extern char HSymbol__special_init_002CEC80[];
extern "C" void MScriptWatcher__script_new(void);
extern "C" void MScriptWatcher__script_init(void);
extern "C" void MScriptWatcher__get_count(void);
extern "C" void MScriptWatcher__set_count(void);
extern "C" void func_00306780(Obj *arg0, void *arg1, void (*arg2)(void));
extern "C" void func_002F36E0(Obj *arg0, void *arg1, void (*arg2)(void));
extern "C" void func_002F3860(Obj *arg0, Str *arg1, void (*arg2)(void), void (*arg3)(void));

extern "C" void mScriptWatcher__registerNatives(Obj *arg0) {
    Str s;
    {
        Str *ps = &s;
        const char *src = "MScriptWatcher";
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
    adhoc__writeWordAt0x2C(arg0, mWatcher__GetClassID());
    func_00306780(arg0, HSymbol__special_new_002CEC80, MScriptWatcher__script_new);
    func_002F36E0(arg0, HSymbol__special_init_002CEC80, MScriptWatcher__script_init);
    {
        Str *ps = &s;
        const char *src = "count";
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
        func_002F3860(arg0, &s, MScriptWatcher__get_count, MScriptWatcher__set_count);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
}
