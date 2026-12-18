#include "types.h"
struct Rep { s32 len, cap, ref, sel; };
struct S00659988 { const char *name; };
struct Str { char *p; s32 pad[3]; };
struct VEntry { short delta; short index; void (*fn)(Str *, void *); };
struct Obj { char pad0[4]; char *vtbl; };
extern "C" void mModelFaceHandle__destroy(void *, int) throw();
extern "C" void mModelFace__initHandleFromCast(void *, void *) throw();
extern "C" void func_002BEB68(s32, Str *);
extern "C" S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *, s32, s32, const char *);
extern "C" void MModelFace__setModelMotionPath(void *arg0, void *arg1, s32 n, Obj **args) {
    s32 tmp[4];
    Str s;
    Str *ps;
    if (n > 0) {
        mModelFace__initHandleFromCast(tmp, arg1);
        {
            Obj *o = *args;
            s32 h = tmp[0];
            ps = &s;
            VEntry *e = (VEntry *)(o->vtbl + 0x18);
            e->fn(ps, (char *)o + e->delta);
            func_002BEB68(h, ps);
        }
        {
            Rep *q = (Rep *)(ps->p - 0x10);
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        mModelFaceHandle__destroy(tmp, 2);
    }
}
