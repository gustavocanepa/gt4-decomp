#include "types.h"

struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct String { char *dat; char pad[0xC]; };
struct S00659988 { const char *name; };

struct Info {
    char pad0[0x18];
    s32 id;
    char name[0x20];
    s32 type;
    char kind;
    char msg[0x3F];
};

struct Self {
    char pad0[0x18];
    s32 x18;
    char pad1C[0x1BC - 0x1C];
    void *obj;
    s32 out;
    char x1C4[4];
    s32 x1C8;
    s32 x1CC;
    char name[0x20];
};

extern "C" void RefHandle__initEmpty_0030BB18(void *);


extern "C" void RefHandle__initEmpty_0030BB18(void *);
struct Value { s32 p; Value() { RefHandle__initEmpty_0030BB18(this); } };
struct VObj {
    char pad0[4];
    char *vtbl;
};

struct VEntryCall {
    short delta;
    short index;
    void (*fn)(void *, s32 *, s32, s32 *);
};

struct VEntryStr {
    short delta;
    short index;
    void (*fn)(s32 *, void *);
};

extern StringRep D_00659FA8;
extern char D_00645570[];
extern char D_006959D8[];
extern char D_00696D38[];
extern char D_00696D28[];
extern char D_00695AE0[];
extern char D_00696D48[];
extern char D_00696D50[];

extern "C" char *func_005C2560(StringRep *r);
extern "C" String *func_005C2630(String *str, u32 pos, u32 n1, const char *s, u32 n2);
extern "C" u32 func_0057F260(const char *s);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 func_004F7AE8(void *, Info *);
extern "C" void online__adjustArg0By0x1D0(Self *, char *);
extern "C" s32 func_001F2BB0(Self *, const char *, s32);
extern "C" int newlib__snprintf(char *, u32, const char *, ...);
struct Pipe; extern "C" void mPipeHandle__copyRetained(void *, char *);
extern "C" void mPipeHandle__destroy(void *, int);
extern "C" void func_00227BE0(s32, const char *);
extern "C" void *RefHandle__initEmpty_002FA120(void *);
extern "C" void hFunctionObjectHandle__destroy(void *, int);
extern "C" s32 HSymID__GetID(String *);
extern "C" void func_003069F8(void *, void *, s32 *);
extern "C" void RefHandle__initEmpty_0030BB18(void *);
extern "C" void RefHandle__destroy_00309378(void *, int);
extern "C" void func_002117A0(void *);
extern "C" s32 ui__readWordAt0x20_00213158(s32);
extern "C" s32 ui__readWordIndexedAt0xBCStride4(s32, s32);
extern "C" void mManagerHandle__destroy(void *, int);
extern "C" void mRenderContextHandle__initRetained(void *, const s32 *);
extern "C" void mRenderContextHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(s32 *, String *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);


static inline char *grab(StringRep *r) {
    if (r->selfish)
        return func_005C2560(r);
    ++r->ref;
    return (char *)(r + 1);
}

static inline void construct(String *str, const char *s) {
    str->dat = grab(&D_00659FA8);
    func_005C2630(str, 0, (u32)-1, s, func_0057F260(s));
}

static inline void release(String *s) {
    StringRep *q = (StringRep *)(s->dat - 0x10);
    if (--q->ref == 0) {
        s32 size = q->res + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline const char *c_str(String *s) {
    char *p = s->dat;
    int len = ((int *)p)[-4];
    if (len == 0) return D_006959D8;
    p[len] = 0;
    return s->dat;
}

static inline void set_arg(s32 *dst, s32 *src) {
    if (dst != src) {
        s32 newVal = *src;
        if (newVal != 0)
            RefCounter__retain(newVal);
        s32 oldVal = *dst;
        if (oldVal != 0)
            RefCounter__release(oldVal);
        *dst = newVal;
    }
}

extern "C" void func_001FA3F0(Self *self) {
    Info info;
    char buf[0x80];
    s32 h[4];
    s32 ret[4];
    String s;

    if (!func_004F7AE8(D_00645570, &info))
        return;
    if (info.type == 1) {
        if (self->x1C8 == 0 && self->x1CC < 0) {
            self->x1CC = info.id;
            online__adjustArg0By0x1D0(self, info.name);
        }
        if (self->x1CC == info.id) {
            newlib__snprintf(buf, 0x80, D_00696D28, self->name, info.msg);
            s32 *t = h;
            mPipeHandle__copyRetained(t, self->x1C4);
            func_00227BE0(t[0], buf);
            mPipeHandle__destroy(t, 2);
        } else if (self->obj) {
            s32 *ph = h;
            RefHandle__initEmpty_002FA120(ph);
            s32 *pv = ret;
            construct(&s, D_00696D38);
            *pv = HSymID__GetID(&s);
            func_003069F8(self->obj, ph, pv);
            release(&s);
            if (*ph) {
                RefHandle__initEmpty_0030BB18(pv);
                Value args[2];
                s32 tmp[4];
                String s2;
                s32 v;
                s32 *pa = &args[0].p;
                s32 *pt = tmp;
                func_002117A0(pt);
                s32 x = ui__readWordIndexedAt0xBCStride4(ui__readWordAt0x20_00213158(*pt), 0);
                mManagerHandle__destroy(pt, 2);
                v = x;
                mRenderContextHandle__initRetained(pt, &v);
                set_arg(pa, pt);
                mRenderContextHandle__destroy(pt, 2);
                s32 *pa1 = &args[1].p;
                construct(&s2, info.msg);
                hString__allocateHandle(pt, &s2);
                set_arg(pa1, pt);
                hStringHandle__destroy(pt, 2);
                release(&s2);
                {
                    VObj *o = (VObj *)*ph;
                    VEntryCall *e = (VEntryCall *)(o->vtbl + 0xA8);
                    e->fn((char *)o + e->delta, pv, 2, pa);
                }
                {
                    VObj *o = (VObj *)*pv;
                    VEntryStr *e = (VEntryStr *)(o->vtbl + 0x18);
                    e->fn(pt, (char *)o + e->delta);
                    func_001F2BB0(self, c_str((String *)pt), info.id);
                    release((String *)pt);
                }
                {
                    s32 *q = &args[2].p;
                    while (pa != q) {
                        --q;
                        RefHandle__destroy_00309378(q, 2);
                    }
                }
                RefHandle__destroy_00309378(pv, 2);
            }
            hFunctionObjectHandle__destroy(ph, 2);
        }
    } else if (self->x18 || __builtin_expect(info.type, 0)) {
        switch (info.kind) {
        case '0':
        case '1':
        case '2':
            newlib__snprintf(buf, 0x80, D_00695AE0, info.name, info.msg);
            break;
        case '3':
            newlib__snprintf(buf, 0x80, D_00696D48, D_00696D50, info.msg);
            break;
        }
        func_00227BE0(self->out, buf);
    }
}
