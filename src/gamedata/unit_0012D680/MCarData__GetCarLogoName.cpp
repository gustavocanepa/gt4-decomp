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

union U {
    Str s;
    s32 h[4];
};

struct VEntry {
    short delta;
    short index;
    void (*fn)(void *, void *);
};

/* Layout backed by include/gt4/hObject.h and bastring.h:
 *   VObj: HObjectHeader vtable slot 3 (0x18 / 8) is toString(Str *) const
 *   Rep: GCC 2.96 basic_string header at p - sizeof(Rep)
 */
struct VObj {
    char pad0[4];
    VEntry *vtbl;
};

extern char D_0068E7F8[];

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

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


extern Rep D_00659FA8;
extern "C" char *func_005C2560(Rep *arg0);
extern "C" s32 func_0057F260(const char *arg0);
extern "C" void func_005C2630(Str *arg0, s32 pos, s32 n, const char *text, s32 length);
extern "C" void hString__allocateHandle(void *arg0, Str *arg1);
extern "C" void hStringHandle__destroy(void *arg0, s32 arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
static inline void empty(Str *s) {
    Rep *q = &D_00659FA8;
    char *p;
    if (q->sel != 0) {
        p = func_005C2560(q);
    } else {
        q->ref = q->ref + 1;
        p = (char *)(q + 1);
    }
    s->p = p;
}
extern char D_0068E800[], D_0068BB20[], D_0068E810[];
extern "C" Str *adhoc__add0x10ToInput_00314920(s32);
extern "C" const char *func_00447E38(const char *, s32 *);
static inline void append(Str *s, const char *text) {
    s32 length = func_0057F260(text);
    func_005C2630(s, ((Rep *)s->p)[-1].len, 0, text, length);
}
extern "C" void MCarData__GetCarLogoName(s32 *arg0, s32 arg1, void *arg2) {
    if (arg1 > 0) {
        U input;
        s32 flag[4];
        union Work {
            struct { U out; Str str; } missing;
            struct { Str str; s32 spare[4]; U out; } modified;
            struct { U out; s32 spare[8]; Str str; } plain;
        } work;
        U *pu;
        Str *ps;
        const char *name;
        const char *value;
        s32 newVal, oldVal;
        hString__initHandleFromCast(&input, arg2);
        flag[0] = 0;
        name = func_00447E38(c_str(adhoc__add0x10ToInput_00314920(input.h[0])), flag);
        if (!name) {
                value = D_0068E800;
                ps = &work.missing.str;
                empty(ps);
                func_005C2630(ps, 0, -1, value, func_0057F260(value));
                pu = &work.missing.out;
            hString__allocateHandle(pu, ps);
        if (arg0 != pu->h) {
            newVal = pu->h[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        hStringHandle__destroy(pu, 2);
        release(ps);
                goto done;

        } else if (flag[0]) {
                value = D_0068BB20;
                ps = &work.modified.str;
                empty(ps);
                func_005C2630(ps, 0, -1, value, func_0057F260(value));
                append(ps, D_0068E810);
                append(ps, name);
                pu = &work.modified.out;
            hString__allocateHandle(pu, ps);
        if (arg0 != pu->h) {
            newVal = pu->h[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        hStringHandle__destroy(pu, 2);
        release(ps);
                goto done;

        } else goto plain;
plain:
        {
            ps = &work.plain.str;
            empty(ps);
            func_005C2630(ps, 0, -1, name, func_0057F260(name));
            pu = &work.plain.out;
            hString__allocateHandle(pu, ps);
        if (arg0 != pu->h) {
            newVal = pu->h[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        hStringHandle__destroy(pu, 2);
        release(ps);
        }
done:
        hStringHandle__destroy(&input, 2);
    }
}
