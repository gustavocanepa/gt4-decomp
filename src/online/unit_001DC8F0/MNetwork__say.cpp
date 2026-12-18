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
extern char D_00695A30[];

extern "C" void mNetworkHandle__destroy(void *, int) throw();
extern "C" void mNetwork__initHandleFromCast(void *, void *) throw();
extern "C" s32 func_001F1578(void *);
extern "C" s32 func_001F15A0(void *);
extern "C" s32 func_001F2BB0(void *, const char *, s32);
extern "C" void func_00227BE0(void *, const char *);
extern "C" s32 newlib__snprintf(char *, s32, const char *, ...);
extern "C" void HInt__dtor(void *, int);
extern "C" void adhoc__boxInt(void *, s32);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline Rep *str_rep(Str *s) { return (Rep *)s->p - 1; }
static inline char *rep_data(Rep *r) { return (char *)(r + 1); }
static inline s32 str_length(Str *s) { return str_rep(s)->len; }
static inline void str_terminate(Str *s) { rep_data(str_rep(s))[str_length(s)] = 0; }
static inline const char *c_str(Str *s) {
    if (str_length(s) == 0) return D_006959D8;
    str_terminate(s);
    return rep_data(str_rep(s));
}

static inline s32 vcall58(VObj *o) {
    VEntryI *e = (VEntryI *)(o->vtbl + 0x58);
    return e->fn((char *)o + e->delta);
}

static inline void vcall18(Str *ret, VObj *o) {
    VEntryV *e = (VEntryV *)(o->vtbl + 0x18);
    e->fn(ret, (char *)o + e->delta);
}

extern "C" void MNetwork__say(void **arg0, void *arg1, s32 arg2, VObj **arg3) {
    Str sp0;
    if (arg2 > 0) {
        mNetwork__initHandleFromCast(&sp0, arg1);
        Str *result;
        if (func_001F1578(sp0.p) == 0) {
            Str tt;
            Str *t = &tt;
            adhoc__boxInt(t, 0);
            if ((void *)arg0 != (void *)t) {
                void *p = t->p;
                if (p != 0) {
                    RefCounter__retain(p);
                }
                if (*arg0 != 0) {
                    RefCounter__release(*arg0);
                }
                *arg0 = p;
            }
            result = t;
        } else {
            Str hh;
            Str *h = &hh;
            char buf[0x80];
            vcall18(&hh, arg3[0]);
            const char *name = c_str(&hh);
            str_release(&hh);
            if (func_001F2BB0(sp0.p, name, -1) == 0) {
                adhoc__boxInt(h, 0);
                if ((void *)arg0 != (void *)h) {
                    void *p = h->p;
                    if (p) RefCounter__retain(p);
                    if (*arg0) RefCounter__release(*arg0);
                    *arg0 = p;
                }
            } else {
                newlib__snprintf(buf, 0x80, D_00695A30, func_001F15A0(sp0.p), name);
                func_00227BE0(*(void **)((char *)sp0.p + 0x1C0), buf);
                adhoc__boxInt(h, 1);
                if ((void *)arg0 != (void *)h) {
                    void *p = h->p;
                    if (p) RefCounter__retain(p);
                    if (*arg0) RefCounter__release(*arg0);
                    *arg0 = p;
                }
            }
            result = h;
        }
        HInt__dtor(result, 2);
        mNetworkHandle__destroy(&sp0, 2);
        return;
    }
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
}
