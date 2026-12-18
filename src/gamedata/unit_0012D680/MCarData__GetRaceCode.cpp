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
 *   VObj: HObjectHeader vtable slot 3 (0x18 / 8) is toString(Str *) const, slot 11 (0x58 / 8) is toInt() const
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
extern "C" const char *func_00314AD8(s32 arg0);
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
extern "C" s32 func_00448AD0(const char *, void *);
extern "C" void func_00446F90(void *);
extern "C" s32 func_004470E8(void *, long long);
extern "C" const char *SPEC_DATABASE__RaceSpec__getRaceLabel(void *);
extern "C" void func_00446FC8(void *, s32);
static inline s32 v_int(VObj *o) {
    VEntry *e = &o->vtbl[11];
    return ((s32 (*)(void *))e->fn)((char *)o + e->delta);
}
extern "C" void MCarData__GetRaceCode(s32 *arg0, s32 arg1, VObj **arg2) {
    if (arg1 >= 2) {
        long long dest[10];
        U u;
        union Work { s32 record[44]; struct { s32 spare[4]; Str str; } s; } work;
        U *pu;
        Str *ps;
        const char *label;
        s32 success, kind, index;
        long long code;
        s32 newVal, oldVal;
        label = 0;
        pu = &u;
        hString__initHandleFromCast(pu, arg2);
        success = func_00448AD0(func_00314AD8(pu->h[0]), dest);
        hStringHandle__destroy(pu, 2);
        if (success) {
            kind = v_int(arg2[1]);
            index = 0;
            if (arg1 >= 3) index = v_int(arg2[2]);
            if (index >= 3) index = 2;
            if (!kind) code = dest[index];
            else code = (dest + 3)[index];
            if (code != -1) {

                void *p = work.record;
                func_00446F90(p);
                if (func_004470E8(p, code)) label = SPEC_DATABASE__RaceSpec__getRaceLabel(p);
                func_00446FC8(p, 2);
            }
        }
        if (label) {

            ps = &work.s.str;
            empty(ps);
            func_005C2630(ps, 0, -1, label, func_0057F260(label));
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
    }
}
