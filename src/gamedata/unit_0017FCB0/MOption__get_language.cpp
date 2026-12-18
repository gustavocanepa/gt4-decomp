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
    char pad[0xC];
};

struct Inner {
    char pad[0x10];
    s32 p10;
};

struct Handle {
    Inner *p;
    char pad[0xC];
};

struct VEntry {
    s16 delta;
    s16 index;
    Str (*fn)(void *);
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
extern char D_006915D0[];

static inline Inner *get(Handle *h) {
    return h->p;
}

extern "C" void mOptionHandle__destroy(void *arg0, int arg1);
extern "C" void *mOption__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);
extern "C" const char *race__forwardWordAt0xC(s32 arg0);
extern "C" void func_004367E0(s32 arg0, const char *arg1);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)s->p - 1;
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

extern "C" void MOption__get_language(s32 *arg0, void *arg1, s32 arg2, VObj **arg3) {
    Handle buf;
    if (arg2 > 0) {
        mOption__initHandleFromCast(&buf, arg1);
        {
            Inner *op = buf.p;
            VObj *o = *arg3;
            VEntry *e = &o->vtbl[3];
            const char *c;
            s32 len;
            Str t = e->fn((char *)o + e->delta);
            Str *pt = &t;
            len = ((Rep *)pt->p - 1)->len;
            if (len == 0) {
                c = D_006915D0;
            } else {
                pt->p[len] = 0;
                c = pt->p;
            }
            func_004367E0(op->p10, c);
            str_release(pt);
        }
        mOptionHandle__destroy(&buf, 2);
    } else {
        Handle h;
        Str s;
        Str *ps;
        s32 newVal;
        s32 oldVal;
        const char *src;
        mOption__initHandleFromCast(&buf, arg1);
        ps = &s;
        src = race__forwardWordAt0xC(get(&buf)->p10);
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
        {
            Handle *ph = &h;
            hString__allocateHandle(ph, ps);
            if ((void *)arg0 != (void *)ph) {
                newVal = (s32)ph->p;
                if (newVal != 0) {
                    RefCounter__retain(newVal);
                }
                oldVal = *arg0;
                if (oldVal != 0) {
                    RefCounter__release(oldVal);
                }
                *arg0 = newVal;
            }
            hStringHandle__destroy(ph, 2);
        }
        str_release(ps);
        mOptionHandle__destroy(&buf, 2);
    }
}
