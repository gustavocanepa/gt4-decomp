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

struct VEntryV {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *);
};

struct VObj {
    char pad[4];
    char *vtbl;
};

struct Arg {
    char pad[8];
    VObj *a;
    VObj *b;
};

extern char D_00692090[];

extern "C" s32 func_001908C0(s32 a, void *b) throw();
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" s32 func_004382F8(const char *);
extern "C" s32 func_00438588(s32, const char *, s32);
extern "C" struct S00659988 *typeInfo__Char(void);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline void vcall18(Str *ret, VObj *o) {
    VEntryV *e = (VEntryV *)(o->vtbl + 0x18);
    e->fn(ret, (char *)o + e->delta);
}

static inline Rep *str_rep(Str *s) { return (Rep *)s->p - 1; }
static inline char *rep_data(Rep *r) { return (char *)(r + 1); }
static inline s32 str_length(Str *s) { return str_rep(s)->len; }
static inline void str_terminate(Str *s) { rep_data(str_rep(s))[str_length(s)] = 0; }
static inline const char *c_str(Str *s) {
    if (str_length(s) == 0) return D_00692090;
    str_terminate(s);
    return rep_data(str_rep(s));
}

extern "C" void MOption__setButtonConfig(s32 arg0, s32 arg1, s32 arg2, Arg *arg3) {
    if (arg2 < 4) return;
    {
        Str sp0;
        s32 h = func_001908C0(arg1, arg3);
        const char *c1;
        const char *c2;
        if (h == 0) return;
        vcall18(&sp0, arg3->a);
        c1 = c_str(&sp0);
        str_release(&sp0);
        vcall18(&sp0, arg3->b);
        c2 = c_str(&sp0);
        str_release(&sp0);
        func_00438588(h, c1, func_004382F8(c2));
    }
}
