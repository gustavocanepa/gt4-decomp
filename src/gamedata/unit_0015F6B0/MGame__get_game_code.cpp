/* Script property accessor: when n > 0 it works as the setter and copies the string value held by handle arg3 into the char buffer reached through the object handle at +0x10 (offset +0x4); otherwise it works as the getter and returns, through the handle *out, a new string built from the char data at offset +0x84 of the same record. The setter and the getter use different offsets in the record (as in the source). Registered with the script engine as get_game_code / set_game_code at one shared address (config/adhoc_methods.txt). The record layout is not determined. */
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

struct Handle {
    void *p;
    char pad[0xC];
};

struct Inner {
    s32 a;
    char text[4];
};

struct Obj {
    char pad0[0x10];
    Inner *in;
};

struct OHandle {
    Obj *p;
    char pad[0xC];
};

extern Rep D_00659FA8;
extern char D_006901F0[];

extern "C" void mGameHandle__destroy(void *arg0, int arg1);
extern "C" void *mGame__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" Str *adhoc__add0x10ToInput_00314920(void *arg0);
extern "C" void hString__allocateHandle(void *arg0, void *arg1);
extern "C" void race__adjustArg0By0x80(char *dst, const char *src);
extern "C" void RefCounter__retain(void *p);
extern "C" void RefCounter__release(void *p);
extern "C" char *func_005C2560(Rep *r);
extern "C" s32 func_0057F260(const char *s);
extern "C" void *func_005C2630(Str *s, s32 pos, s32 n, const char *src, s32 len);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

static inline void str_release(Str *s) {
    Rep *q = (Rep *)(s->p - 0x10);
    if (--q->ref == 0) {
        s32 size = q->cap + 0x10;
        adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
    }
}

static inline char *grab(Rep *r) {
    if (r->sel != 0) {
        return func_005C2560(r);
    }
    r->ref++;
    return (char *)(r + 1);
}

static inline const char *c_str(Str *t) {
    s32 len = *(s32 *)(t->p - 0x10);
    if (len == 0) return D_006901F0;
    t->p[len] = 0;
    return t->p;
}

extern "C" void MGame__get_game_code(void **out, void *gameObject, s32 n, void *newValue) {
    OHandle record;
    Handle tmp;
    Handle result;
    Str text;
    if (n > 0) {
        mGame__initHandleFromCast(&record, gameObject);
        {
            Handle *pt = &tmp;
            hString__initHandleFromCast(pt, newValue);
            {
                char *dst = *(char **)((char *)record.p + 0x10) + 0x4;
                race__adjustArg0By0x80(dst, c_str(adhoc__add0x10ToInput_00314920(pt->p)));
            }
            hStringHandle__destroy(pt, 2);
        }
        mGameHandle__destroy(&record, 2);
    } else {
        mGame__initHandleFromCast(&record, gameObject);
        {
            Str *ps;
            const char *src;
            char *d;
            ps = &text;
            src = *(char **)((char *)record.p + 0x10) + 0x84;
            if (D_00659FA8.sel != 0) {
                d = func_005C2560(&D_00659FA8);
            } else {
                d = (char *)(&D_00659FA8 + 1);
                D_00659FA8.ref++;
            }
            ps->p = d;
            func_005C2630(ps, 0, -1, src, func_0057F260(src));
            {
                Handle *ph = &result;
                hString__allocateHandle(ph, ps);
                if ((void *)out != (void *)ph) {
                    void *p = ph->p;
                    if (p != 0) {
                        RefCounter__retain(p);
                    }
                    if (*out != 0) {
                        RefCounter__release(*out);
                    }
                    *out = p;
                }
                hStringHandle__destroy(ph, 2);
            }
            str_release(ps);
        }
        mGameHandle__destroy(&record, 2);
    }
}
