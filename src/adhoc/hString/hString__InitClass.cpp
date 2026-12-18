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
extern "C" void func_002F36E0(Obj *arg0, void *arg1, void (*arg2)(void));
extern "C" void func_002F3818(Obj *arg0, Str *arg1, void (*arg2)(void));
extern "C" void func_002F3860(Obj *arg0, Str *arg1, void (*arg2)(void), void (*arg3)(void));
extern "C" void func_00306780(Obj *arg0, void *arg1, void (*arg2)(void));
extern char D_0069E148[];
extern char D_0069E150[];
extern char D_0069E158[];
extern char D_0069E160[];
extern char D_0069E168[];
extern char D_0069E170[];
extern char D_0069E178[];
extern char D_0069E180[];
extern char D_0069E188[];
extern char D_0069E198[];
extern char HSymbol__special_new_003151D8[];
extern char HSymbol__special_init_003151D8[];
extern char HSymbol__OP_ADD_003151D8[];
extern char HSymbol__OP_SUB_003151D8[];
extern char HSymbol__OP_EQ_003151D8[];
extern char HSymbol__OP_NE_003151D8[];
extern char HSymbol__OP_GT_003151D8[];
extern char HSymbol__OP_GE_003151D8[];
extern char HSymbol__OP_LT_003151D8[];
extern char HSymbol__OP_LE_003151D8[];
extern char HSymbol__coerce_003151D8[];
extern "C" void string__script_new(void);
extern "C" void string__script_init(void);
extern "C" void string__get_value(void);
extern "C" void string__set_value(void);
extern "C" void string__get_size(void);
extern "C" void string__coerce(void);
extern "C" void string__at(void);
extern "C" void string__split(void);
extern "C" void string__substr(void);
extern "C" void string__format(void);
extern "C" void string__upcase(void);
extern "C" void string__downcase(void);
extern "C" void string__build(void);

extern "C" void hString__InitClass(Obj *arg0) {
    Str s;
    {
        Str *ps = &s;
        const char *src = D_0069E148;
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
    adhoc__writeWordAt0x2C(arg0, hObject__GetClassID());
    func_00306780(arg0, HSymbol__special_new_003151D8, string__script_new);
    func_002F36E0(arg0, HSymbol__special_init_003151D8, string__script_init);
    {
        Str *ps = &s;
        const char *src = D_0069E150;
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
        func_002F3860(arg0, &s, string__get_value, string__set_value);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s;
        const char *src = D_0069E158;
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
        func_002F3860(arg0, &s, string__get_size, 0);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    func_002F36E0(arg0, HSymbol__OP_ADD_003151D8, 0);
    func_002F36E0(arg0, HSymbol__OP_SUB_003151D8, 0);
    func_002F36E0(arg0, HSymbol__OP_EQ_003151D8, 0);
    func_002F36E0(arg0, HSymbol__OP_NE_003151D8, 0);
    func_002F36E0(arg0, HSymbol__OP_GT_003151D8, 0);
    func_002F36E0(arg0, HSymbol__OP_GE_003151D8, 0);
    func_002F36E0(arg0, HSymbol__OP_LT_003151D8, 0);
    func_002F36E0(arg0, HSymbol__OP_LE_003151D8, 0);
    func_002F36E0(arg0, HSymbol__coerce_003151D8, string__coerce);
    {
        Str *ps = &s;
        const char *src = D_0069E160;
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
        func_002F3818(arg0, &s, string__at);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s;
        const char *src = D_0069E168;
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
        func_002F3818(arg0, &s, string__split);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s;
        const char *src = D_0069E170;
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
        func_002F3818(arg0, &s, string__substr);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s;
        const char *src = D_0069E178;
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
        func_002F3818(arg0, &s, string__format);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s;
        const char *src = D_0069E180;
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
        func_002F3818(arg0, &s, string__upcase);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s;
        const char *src = D_0069E188;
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
        func_002F3818(arg0, &s, string__downcase);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    {
        Str *ps = &s;
        const char *src = D_0069E198;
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
        func_002F3818(arg0, &s, string__build);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
}
