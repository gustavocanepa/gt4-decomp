/* Script property accessor MOption default_language: with arguments (argCount > 0) it acts as the setter, converting the string in args[0] to a number with func_004398C0 and storing it in the default_language field of the option block; otherwise it acts as the getter and converts the stored value back to a name with race__addressOfGlobal0x6A6240, returning it as a new script string through *out (retain new, release old). The string/number table lookups are named only by position in the source; the semantics of the stored value are inferred from the accessor name. */
#include "types.h"

struct Rep {
    s32 len;
    s32 cap;
    s32 ref;
    s32 sel;
};

struct Str {
    char *p;
    char pad[0xC];
};

struct S00659988 {
    const char *name;
};

struct OptionData {
    char pad[0x1650];
    char default_language[1];
};

struct Inner {
    char pad[0x10];
    OptionData *p10;
};

struct Handle {
    Inner *p;
    char pad[0xC];
};

struct VEntry_18 { s16 delta; s16 index; void (*fn)(void *, void *); };
struct VObj_18 { char pad0[4]; VEntry_18 *vtbl; };
static inline void vcall_18_ret(void *ret, VObj_18 *o) {
    VEntry_18 *e = &o->vtbl[3];
    e->fn(ret, (char *)o + e->delta);
}
extern char D_006915D0[];
extern Rep D_00659FA8;
extern "C" void *mOption__initHandleFromCast(void *, void *) throw();
extern "C" void func_004398C0(s32, const char *);
extern "C" void mOptionHandle__destroy(void *, s32) throw();
extern "C" s32 race__addressOfGlobal0x6A6240(s32);
extern "C" char * func_005C2560(Rep *);
extern "C" s32 func_0057F260(s32) throw();
extern "C" void func_005C2630(void *, s32, s32, s32, s32);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);
extern "C" void hStringHandle__destroy(void *, s32);
extern "C" struct S00659988 * typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)s->p - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MOption__get_default_language(s32 *out, void *object, s32 argCount, VObj_18 **args) {
    Handle buf0;
    Str s1;
    s32 buf2[4];
    Str s3;
    s32 v_s0;
    const char *c;
    Str *p_s3;
    s32 *p_s1;
    s32 newVal;
    s32 oldVal;
    if (argCount > 0) {
        mOption__initHandleFromCast(&buf0, object);
        Str *t = &s1;
        Inner *owner = buf0.p;
        vcall_18_ret(t, *args);
        c = 0;
        {
            s32 len = ((Rep *)t->p - 1)->len;
            if (len == 0) {
                c = D_006915D0;
            } else {
                t->p[len] = 0;
                c = t->p;
            }
        }
        func_004398C0((s32)owner->p10->default_language, c);
        str_release(t);
        mOptionHandle__destroy(&buf0, 0x2);
    } else {
        mOption__initHandleFromCast(&buf0, object);
        p_s3 = &s3;
        v_s0 = race__addressOfGlobal0x6A6240((s32)buf0.p->p10->default_language);
        {
            Rep *r = &D_00659FA8;
            char *d;
            if (r->sel != 0) {
                d = func_005C2560(r);
            } else {
                d = (char *)(r + 1);
                r->ref++;
            }
            p_s3->p = d;
        }
        func_005C2630(p_s3, 0, -0x1, v_s0, func_0057F260(v_s0));
        p_s1 = buf2;
        hString__allocateHandle(p_s1, p_s3);
        if (out != p_s1) {
            newVal = *p_s1;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *out;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *out = newVal;
        }
        hStringHandle__destroy(p_s1, 0x2);
        str_release(p_s3);
        mOptionHandle__destroy(&buf0, 0x2);
    }
}
