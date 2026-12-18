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

struct Reader {
    union { void *vtbl; s32 word; } u;
    f32 *dst;
    char pad8[8];
};

struct Obj {
    char pad0[0xB0];
    f32 padLeft;
    f32 padRight;
    f32 padTop;
    f32 padBottom;
};

extern Rep D_00659FA8;
extern void *MfloatReader__vtable;

extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 MWidgetReader__structor_0(Obj *self, void *node);
extern "C" s32 func_0020FD38(void *node, Str *name, Reader *r);
extern "C" void MReaderBase__dtor(Reader *r, s32 flags);
extern "C" void ui__writeFloatAt0xB0(Obj *self, f32 v);
extern "C" void ui__writeFloatAt0xB4_00200EC0(Obj *self, f32 v);
extern "C" void ui__writeFloatAt0xB8_00200ED0(Obj *self, f32 v);
extern "C" void ui__writeFloatAt0xBC(Obj *self, f32 v);




#define STR_BUILD(SRC) \
    { \
        const char *src = SRC; \
        Rep *r = &D_00659FA8; \
        char *d; \
        if (r->sel != 0) { \
            d = func_005C2560(r); \
        } else { \
            d = (char *)(r + 1); \
            r->ref++; \
        } \
        ps->p = d; \
        func_005C2630(ps, 0, -1, src, func_0057F260(src)); \
    }

#define STR_RELEASE() \
    { \
        Rep *q = (Rep *)(ps->p - 0x10); \
        if (--q->ref == 0) { \
            s32 cap = q->cap + 0x10; \
            adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name); \
        } \
    }

extern "C" bool MfloatReader__structor_0(Obj *self, void *node) {
    union { f32 f; char pad[16]; } v;
    Str s;
    Reader r3;
    Reader r1;
    s32 spare[4];
    Reader r2;
    Str *ps;
    if (MWidgetReader__structor_0(self, node) != 0) {
        return true;
    }
    ps = &s;
    {
        s32 ok;
        Reader *pr;
        STR_BUILD("border_width")
        pr = &r1;
        pr->u.vtbl = &MfloatReader__vtable;
        pr->dst = &v.f;
        ok = func_0020FD38(node, ps, pr);
        pr->u.vtbl = &MfloatReader__vtable;
        MReaderBase__dtor(pr, 0);
        STR_RELEASE()
        if (ok != 0) {
            ui__writeFloatAt0xB0(self, v.f);
            ui__writeFloatAt0xB4_00200EC0(self, v.f);
            return true;
        }
    }
    {
        s32 ok;
        Reader *pr;
        STR_BUILD("border_height")
        pr = &r2;
        pr->u.vtbl = &MfloatReader__vtable;
        pr->dst = &v.f;
        ok = func_0020FD38(node, ps, pr);
        pr->u.vtbl = &MfloatReader__vtable;
        MReaderBase__dtor(pr, 0);
        STR_RELEASE()
        if (ok != 0) {
            ui__writeFloatAt0xB8_00200ED0(self, v.f);
            ui__writeFloatAt0xBC(self, v.f);
            return true;
        }
    }
    {
        s32 ok;
        Reader *pr;
        f32 *dst;
        STR_BUILD("pad_left")
        dst = &self->padLeft;
        pr = &r3;
        pr->u.vtbl = &MfloatReader__vtable;
        pr->dst = dst;
        ok = func_0020FD38(node, ps, pr);
        pr->u.vtbl = &MfloatReader__vtable;
        MReaderBase__dtor(pr, 0);
        STR_RELEASE()
        if (ok != 0) {
            return true;
        }
    }
    {
        s32 ok;
        Reader *pr;
        f32 *dst;
        STR_BUILD("pad_right")
        dst = &self->padRight;
        pr = &r3;
        pr->u.vtbl = &MfloatReader__vtable;
        pr->dst = dst;
        ok = func_0020FD38(node, ps, pr);
        pr->u.vtbl = &MfloatReader__vtable;
        MReaderBase__dtor(pr, 0);
        STR_RELEASE()
        if (ok != 0) {
            return true;
        }
    }
    {
        s32 ok;
        Reader *pr;
        f32 *dst;
        STR_BUILD("pad_top")
        dst = &self->padTop;
        pr = &r3;
        pr->u.vtbl = &MfloatReader__vtable;
        pr->dst = dst;
        ok = func_0020FD38(node, ps, pr);
        pr->u.vtbl = &MfloatReader__vtable;
        MReaderBase__dtor(pr, 0);
        STR_RELEASE()
        if (ok != 0) {
            return true;
        }
    }
    {
        s32 ok;
        Reader *pr;
        f32 *dst;
        STR_BUILD("pad_bottom")
        dst = &self->padBottom;
        pr = &r3;
        pr->u.vtbl = &MfloatReader__vtable;
        pr->dst = dst;
        ok = func_0020FD38(node, ps, pr);
        pr->u.vtbl = &MfloatReader__vtable;
        MReaderBase__dtor(pr, 0);
        STR_RELEASE()
        return ok;
    }
}
