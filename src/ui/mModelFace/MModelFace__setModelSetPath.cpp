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

struct Obj {
    char pad0[4];
    char *vtbl;
};

struct VEntry_18 {
    short delta;
    short index;
    void (*fn)(void *, void *);
};

struct VEntry_58 {
    short delta;
    short index;
    s32 (*fn)(void *);
};

extern "C" void mModelFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mModelFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" void func_002BE800(void *self, Str *src);
extern "C" void ui__setBit2At0x308(Obj *arg0, s32 arg1);
extern "C" void ui__setBit3At0x308(Obj *arg0, s32 arg1);
extern "C" void ui__setBit4At0x308(Obj *arg0, s32 arg1);
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);

extern "C" void MModelFace__setModelSetPath(void *arg0, void *arg1, s32 arg2, Obj **arg3) {
    s32 buf[4];
    Str s;
    Str *ps;
    if (arg2 == 4) {
        mModelFace__initHandleFromCast(buf, arg1);
        ps = &s;
        {
            s32 h = buf[0];
            Obj *o = arg3[0];
            VEntry_18 *e = (VEntry_18 *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
            func_002BE800((void *)h, ps);
        }
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 size = q->cap + 0x10;
                adhoc__deallocateAligned(q, size, 4, typeInfo__Char()->name);
            }
        }
        {
            Obj *o1 = arg3[1];
            s32 hv = buf[0];
            VEntry_58 *e1 = (VEntry_58 *)(o1->vtbl + 0x58);
            ui__setBit2At0x308((Obj *)hv, e1->fn((char *)o1 + e1->delta) != 0);
        }
        {
            Obj *o2 = arg3[2];
            s32 hv2 = buf[0];
            VEntry_58 *e2 = (VEntry_58 *)(o2->vtbl + 0x58);
            ui__setBit3At0x308((Obj *)hv2, e2->fn((char *)o2 + e2->delta) != 0);
        }
        {
            Obj *o3 = arg3[3];
            s32 hv3 = buf[0];
            VEntry_58 *e3 = (VEntry_58 *)(o3->vtbl + 0x58);
            ui__setBit4At0x308((Obj *)hv3, e3->fn((char *)o3 + e3->delta) != 0);
        }
        mModelFaceHandle__destroy(buf, 2);
    }
}
