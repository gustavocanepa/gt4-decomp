/* compiler: ee-gcc2.96-no-strict-aliasing */
typedef int s32;
typedef short s16;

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

struct VEntryI {
    s16 delta;
    s16 index;
    s32 (*fn)(void *);
};

struct VEntryV {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *);
};

struct VObj {
    char pad[4];
    char *vtbl;
};

extern char D_006959D8[];
extern char D_00695A90[];
extern char D_006959E0[];

extern "C" void MNetwork__getGameListFilter(void *) throw();
extern "C" void mShellHandle__destroy(void *, int);
extern "C" void func_0023B478(void *);
extern "C" void func_0023CA78(void *, const char *, const char *);
extern "C" void hArrayHandle__destroy(void *, int);
extern "C" void hArray__initHandleFromCast(void *, void *);
extern "C" s32 hArray__size(void *);
extern "C" VObj **HArray__operator_index(void *, s32);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" s32 func_0057DA20(void *, const char *, ...);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_006959D8;
    t->p[len] = 0;
    return t->p;
}

static inline s32 vcall58(VObj *o) {
    VEntryI *e = (VEntryI *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

static inline void vcall18(Str *ret, VObj *o) {
    VEntryV *e = (VEntryV *)(o->vtbl + 0x18);
    e->fn(ret, (char *)o + e->delta);
}

extern "C" void MNetwork__showGameListFilter(void **arg0) {
    Str sp0;
    Str h;
    char buf[0x80];
    Str s;
    MNetwork__getGameListFilter(arg0);
    if (*arg0 == 0) {
        adhoc__boxInt(&sp0, 0);
        if ((void *)arg0 != (void *)&sp0) {
            void *p = sp0.p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        HInt__dtor(&sp0, 2);
        return;
    }
    hArray__initHandleFromCast(&sp0, arg0);
    s32 i = 0;
    s32 n = hArray__size(sp0.p);
    for (; i < n; i++) {
            char *pb = buf;
            hArray__initHandleFromCast(&h, HArray__operator_index(&sp0, i));
            s32 a = vcall58(*HArray__operator_index(&h, 0));
            s32 b = vcall58(*HArray__operator_index(&h, 1));
            s32 c = vcall58(*HArray__operator_index(&h, 2));
            func_0057DA20(pb, D_00695A90, a, b, c);
            Str *ps = &s;
            func_0023B478(ps);
            func_0023CA78(ps->p, pb, D_006959E0);
            mShellHandle__destroy(ps, 2);
            hArrayHandle__destroy(&h, 2);
    }
    adhoc__boxInt(&h, 1);
    Str *ph = &h;
    if ((void *)arg0 != (void *)ph) {
        void *p = ph->p;
        if (p != 0) {
            RefCounter__retain(p);
        }
        if (*arg0 != 0) {
            RefCounter__release(*arg0);
        }
        *arg0 = p;
    }
    HInt__dtor(ph, 2);
    hArrayHandle__destroy(&sp0, 2);
}
