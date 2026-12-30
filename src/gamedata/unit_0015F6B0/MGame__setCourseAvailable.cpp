#include "specdb_key.h"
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
    char pad[12];
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(Str *, void *);
};

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct Hnd {
    char pad[0x10];
    char *p10;
};

extern char D_006901F0[];

extern "C" void func_0015F388(void *arg0, int arg1);
extern "C" void func_0015F3E0(void *arg0, void *arg1);
extern "C" void func_00326798(void *p, s32 size, s32 align, const char *name);
extern "C" void func_0042EA38(void *arg0, unsigned long long arg1);

extern "C" struct S00659988 *func_005C11A8(void);

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) return D_006901F0;
    s->p[len] = 0;
    return s->p;
}

union Slot {
    Str s;
    s32 buf[4];
};

extern "C" void MGame__setCourseAvailable(void *arg0, void *arg1, s32 arg2, Obj **arg3) {
    if (arg2 > 0) {
        Slot u;
        Obj *o = *arg3;
        VEntry *e = (VEntry *)(o->vtbl + 0x18);
        e->fn(&u.s, (char *)o + e->delta);
        SpecDbKey r = func_00447C78(c_str(&u.s));
        {
            Rep *q = (Rep *)(u.s.p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                func_00326798(q, cap, 4, func_005C11A8()->name);
            }
        }
        if (r != -1) {
            func_0015F3E0(&u, arg1);
            s32 h = u.buf[0];
            func_0042EA38(((Hnd *)h)->p10 + 0x36550, (unsigned long long)r);
            func_0015F388(&u, 2);
        }
    }
}
