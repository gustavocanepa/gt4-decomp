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

struct Handle {
    void *p;
    char pad[0xC];
};

union U {
    Str s;
    Handle h;
    s32 w[4];
};

struct VEntry {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *);
};

/* Layout backed by include/gt4/hObject.h and bastring.h:
 *   VObj: HObjectHeader vtable slot 3 (0x18 / 8) is toString(Str *) const
 *   Rep: GCC 2.96 basic_string header at p - sizeof(Rep)
 */
struct VObj {
    char pad[4];
    VEntry *vtbl;
};

extern Rep D_00659FA8;
extern char D_0068E7F8[];
extern char D_0068E830[];

extern "C" int func_00448738(const char *arg0, s32 *arg1, s32 *arg2);
extern "C" int func_00448DF0(int arg0);
extern "C" s32 func_0057F260(const char *s);
extern "C" char *func_005C2560(Rep *r);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);

static inline void vcall(void *ret, VObj *o) {
    VEntry *e = &o->vtbl[3];
    e->fn(ret, (char *)o + e->delta);
}

static inline const char *c_str(Str *s) {
    s32 len = ((Rep *)s->p)[-1].len;
    if (len == 0) {
        return D_0068E7F8;
    }
    s->p[len] = 0;
    return s->p;
}

static inline void release(Str *s) {
    Rep *q = (Rep *)s->p - 1;
    if (--q->ref == 0) {
        s32 cap = q->cap + 0x10;
        adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
    }
}

extern "C" void MCarData__GetTuner(void **arg0, s32 arg1, VObj **arg2) {
    if (arg1 > 0) {
        s32 dest[4];
        U u;
        U *pu;
        s32 spare[4];
        Str s;
        Str *ps;
        const char *src;

        pu = &u;
        vcall(pu, *arg2);
        func_00448738(c_str(&pu->s), dest, &dest[1]);
        release(&pu->s);
        src = (const char *)func_00448DF0(dest[1]);
        ps = &s;
        if (src == 0) {
            src = D_0068E830;
        }
        {
            Rep *r = &D_00659FA8;
            char *d;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            ps->p = d;
        }
        func_005C2630(ps, 0, -1, src, func_0057F260(src));
        hString__allocateHandle(pu, ps);
        if ((void *)arg0 != (void *)pu) {
            void *p = pu->h.p;
            if (p != 0) {
                RefCounter__retain(p);
            }
            if (*arg0 != 0) {
                RefCounter__release(*arg0);
            }
            *arg0 = p;
        }
        hStringHandle__destroy(pu, 2);
        release(ps);
    }
}
