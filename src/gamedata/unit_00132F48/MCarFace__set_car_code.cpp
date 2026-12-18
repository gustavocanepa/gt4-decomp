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
    s32 pad[3];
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

extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void mCarFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mCarFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_0013A730(s32 arg0, Str *arg1);

extern "C" void MCarFace__set_car_code(void *arg0, void *arg1, s32 n, Obj **args) {
    s32 tmp[4];
    Str s;
    Str *ps;
    mCarFace__initHandleFromCast(tmp, arg1);
    {
        Obj *o = *args;
        ps = &s;
        if (o != 0) {
            s32 h;
            VEntry *e;
            h = tmp[0];
            e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
            func_0013A730(h, ps);
            {
                Rep *q = (Rep *)(ps->p - 0x10);
                if (--q->ref == 0) {
                    s32 cap = q->cap + 0x10;
                    adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
                }
            }
        }
    }
    mCarFaceHandle__destroy(tmp, 2);
}
