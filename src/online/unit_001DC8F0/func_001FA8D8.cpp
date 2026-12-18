#include "types.h"

struct StringRep { u32 len; u32 res; u32 ref; u32 selfish; };
struct String { char *dat; char pad[0xC]; };
struct S00659988 { const char *name; };

struct Info {
    s32 idx;
    s32 a;
    s32 b;
    char name[0x24];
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

extern "C" char *func_005C2560(StringRep *r);
extern "C" String *func_005C2630(String *str, u32 pos, u32 n1, const char *s, u32 n2);
extern "C" u32 func_0057F260(const char *s);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" s32 func_004F8D50(void *, Info *);
extern const char *D_00618DF0[];
extern char D_00696E00[];
extern "C" void adhoc__boxInt(s32 *, s32);
extern "C" void HInt__dtor(s32 *, int);
struct Pipe; extern "C" void mPipeHandle__copyRetained(void *, char *);
extern "C" void RefHandle__initEmpty_002FA120(void *);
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

extern "C" void func_001FA8D8(Self *self) {
    Info info;
    s32 h[4];
    s32 ret[4];
    String s;

    if (!self->obj)
        return;
    if (!func_004F8D50(D_00645570, &info))
        return;
    s32 *ph = h;
    const char *name = D_00618DF0[info.idx];
    RefHandle__initEmpty_002FA120(ph);
    s32 *pv = ret;
    construct(&s, D_00696E00);
    *pv = HSymID__GetID(&s);
    func_003069F8(self->obj, ph, pv);
    release(&s);
    if (__builtin_expect(*ph, 0)) {
        RefHandle__initEmpty_0030BB18(pv);
        Value args[5];
        s32 tmp[4];
        String s2;
        String s3;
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
        {
            s32 *pa1 = &args[1].p;
            construct(&s2, name);
            hString__allocateHandle(pt, &s2);
            set_arg(pa1, pt);
            hStringHandle__destroy(pt, 2);
            release(&s2);
        }
        {
            s32 *pa2 = &args[2].p;
            adhoc__boxInt(pt, info.a);
            set_arg(pa2, pt);
        }
        HInt__dtor(pt, 2);
        {
            s32 *pa3 = &args[3].p;
            adhoc__boxInt(pt, info.b);
            set_arg(pa3, pt);
        }
        HInt__dtor(pt, 2);
        {
            s32 *pa4 = &args[4].p;
            construct(&s3, info.name);
            hString__allocateHandle(pt, &s3);
            set_arg(pa4, pt);
            hStringHandle__destroy(pt, 2);
            release(&s3);
        }
        {
            VObj *o = (VObj *)*ph;
            VEntryCall *e = (VEntryCall *)(o->vtbl + 0xA8);
            e->fn((char *)o + e->delta, pv, 5, pa);
        }
        {
            s32 *q = &args[5].p;
            while (pa != q) {
                --q;
                RefHandle__destroy_00309378(q, 2);
            }
        }
        RefHandle__destroy_00309378(pv, 2);
    }
    hFunctionObjectHandle__destroy(ph, 2);
}
