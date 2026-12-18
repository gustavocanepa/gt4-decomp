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
extern "C" struct S00659988 *typeInfo__Char(void);extern char HSymbol__Object_0030BB38[];
extern "C" void func_00305550(Obj *arg0, void *arg1);

extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void adhoc__writeWordAt0x2C(Obj *arg0, s32 arg1);
extern "C" void func_002F36E0(Obj *arg0, void *arg1, void (*arg2)(void));
extern "C" void func_002F3818(Obj *arg0, Str *arg1, void (*arg2)(void));
extern "C" void func_002F3860(Obj *arg0, Str *arg1, void (*arg2)(void), void (*arg3)(void));
extern "C" void func_00306780(Obj *arg0, void *arg1, void (*arg2)(void));
extern char D_0069DDC8[];
extern char D_0069DDD8[];
extern char D_0069DDE0[];
extern char D_0069DDE8[];
extern char D_0069DDF8[];
extern char D_0069DE00[];
extern char D_0069DE10[];
extern char D_0069DE20[];
extern char D_0069DE30[];
extern char D_0069DE38[];
extern char HSymbol__special_new_0030BB38[];
extern char HSymbol__isInstanceOf_0030BB38[];
extern char HSymbol__coerce_0030BB38[];
extern char HSymbol__OP_ADD[];
extern char HSymbol__OP_AND[];
extern char HSymbol__OP_DIV[];
extern char HSymbol__OP_EQ[];
extern char HSymbol__OP_GE[];
extern char HSymbol__OP_GT[];
extern char HSymbol__OP_INVERT[];
extern char HSymbol__OP_LE[];
extern char HSymbol__OP_LSHIFT[];
extern char HSymbol__OP_LT[];
extern char HSymbol__OP_MOD[];
extern char HSymbol__OP_MUL[];
extern char HSymbol__OP_NE[];
extern char HSymbol__OP_NOT[];
extern char HSymbol__OP_OROR[];
extern char HSymbol__OP_ANDAND[];
extern char HSymbol__OP_OR[];
extern char HSymbol__OP_POST_DECREMENT[];
extern char HSymbol__OP_POST_INCREMENT[];
extern char HSymbol__OP_POW[];
extern char HSymbol__OP_PRE_DECREMENT[];
extern char HSymbol__OP_PRE_INCREMENT[];
extern char HSymbol__OP_RSHIFT[];
extern char HSymbol__OP_SUB[];
extern char HSymbol__OP_UMINUS[];
extern char HSymbol__OP_UPLUS[];
extern char HSymbol__OP_XOR[];
extern "C" void Object__script_new(void);
extern "C" void Object__isInstanceOf(void);
extern "C" void adhoc__toString(void);
extern "C" void adhoc__toFloat(void);
extern "C" void adhoc__toInt(void);
extern "C" void adhoc__get_class_id(void);
extern "C" void adhoc__get_rc_size(void);
extern "C" void adhoc__get_rc_class(void);
extern "C" void adhoc__get_rc_count(void);
extern "C" void adhoc__get_weak_count(void);
extern "C" void adhoc__dump(void);
extern "C" void adhoc__getDeepCopy(void);
extern "C" void Object__coerce(void);
extern "C" void Object__op_eq(void);
extern "C" void Object__op_ne(void);

extern "C" void hObject__InitClass(Obj *arg0) {
    Str s;
    func_00305550(arg0, HSymbol__Object_0030BB38);
    adhoc__writeWordAt0x2C(arg0, 0);
    func_00306780(arg0, HSymbol__special_new_0030BB38, Object__script_new);
    func_002F36E0(arg0, HSymbol__isInstanceOf_0030BB38, Object__isInstanceOf);
    {
        Str *ps = &s;
        const char *src = D_0069DDC8;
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
        func_002F3818(arg0, &s, adhoc__toString);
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
        const char *src = D_0069DDD8;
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
        func_002F3818(arg0, &s, adhoc__toFloat);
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
        const char *src = D_0069DDE0;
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
        func_002F3818(arg0, &s, adhoc__toInt);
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
        const char *src = D_0069DDE8;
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
        func_002F3860(arg0, &s, adhoc__get_class_id, 0);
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
        const char *src = D_0069DDF8;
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
        func_002F3860(arg0, &s, adhoc__get_rc_size, 0);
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
        const char *src = D_0069DE00;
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
        func_002F3860(arg0, &s, adhoc__get_rc_class, 0);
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
        const char *src = D_0069DE10;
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
        func_002F3860(arg0, &s, adhoc__get_rc_count, 0);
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
        const char *src = D_0069DE20;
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
        func_002F3860(arg0, &s, adhoc__get_weak_count, 0);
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
        const char *src = D_0069DE30;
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
        func_002F3818(arg0, &s, adhoc__dump);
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
        const char *src = D_0069DE38;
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
        func_002F3818(arg0, &s, adhoc__getDeepCopy);
        {
            Rep *q = (Rep *)(s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
    }
    func_002F36E0(arg0, HSymbol__coerce_0030BB38, Object__coerce);
    func_002F36E0(arg0, HSymbol__OP_ADD, 0);
    func_002F36E0(arg0, HSymbol__OP_AND, 0);
    func_002F36E0(arg0, HSymbol__OP_DIV, 0);
    func_002F36E0(arg0, HSymbol__OP_EQ, Object__op_eq);
    func_002F36E0(arg0, HSymbol__OP_GE, 0);
    func_002F36E0(arg0, HSymbol__OP_GT, 0);
    func_002F36E0(arg0, HSymbol__OP_INVERT, 0);
    func_002F36E0(arg0, HSymbol__OP_LE, 0);
    func_002F36E0(arg0, HSymbol__OP_LSHIFT, 0);
    func_002F36E0(arg0, HSymbol__OP_LT, 0);
    func_002F36E0(arg0, HSymbol__OP_MOD, 0);
    func_002F36E0(arg0, HSymbol__OP_MUL, 0);
    func_002F36E0(arg0, HSymbol__OP_NE, Object__op_ne);
    func_002F36E0(arg0, HSymbol__OP_NOT, 0);
    func_002F36E0(arg0, HSymbol__OP_OROR, 0);
    func_002F36E0(arg0, HSymbol__OP_ANDAND, 0);
    func_002F36E0(arg0, HSymbol__OP_OR, 0);
    func_002F36E0(arg0, HSymbol__OP_POST_DECREMENT, 0);
    func_002F36E0(arg0, HSymbol__OP_POST_INCREMENT, 0);
    func_002F36E0(arg0, HSymbol__OP_POW, 0);
    func_002F36E0(arg0, HSymbol__OP_PRE_DECREMENT, 0);
    func_002F36E0(arg0, HSymbol__OP_PRE_INCREMENT, 0);
    func_002F36E0(arg0, HSymbol__OP_RSHIFT, 0);
    func_002F36E0(arg0, HSymbol__OP_SUB, 0);
    func_002F36E0(arg0, HSymbol__OP_UMINUS, 0);
    func_002F36E0(arg0, HSymbol__OP_UPLUS, 0);
    func_002F36E0(arg0, HSymbol__OP_XOR, 0);
}
