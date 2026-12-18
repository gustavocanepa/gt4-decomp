#include "types.h"
struct Rep { s32 len; s32 cap; s32 ref; s32 sel; };
struct S00659988 { const char *name; };
struct Str { char *p; int pad[3]; };
struct H { s32 p; s32 pad[3]; };
struct VEntryB { short delta; short index; void (*fn)(Str *, void *); };
struct Obj { char pad0[4]; char *vtbl; };
extern "C" struct S00659988 *typeInfo__Char(void);
extern "C" void adhoc__deallocateAligned(void *p, s32 size, s32 align, const char *name);
extern "C" void hArrayHandle__destroy(void *, int) throw();
extern "C" void hArray__initHandleFromCast(void *) throw();
extern "C" void func_002EF1C8(Str *, s32, Str *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" void hString__allocateHandle(void *, void *);
extern "C" void RefCounter__retain(s32);
extern "C" void RefCounter__release(s32);

extern "C" void adhoc__pack(s32 *self, s32 unused, s32 flag, Obj **arg3) {
    if (flag == 1) {
        H it;
        H h;
        Str s20;
        Str s30;
        hArray__initHandleFromCast(&it);
        Obj *o = *arg3;
        s32 itp = it.p;
        Str *ps30 = &s30;
        VEntryB *e = (VEntryB *)(o->vtbl + 0x18);
        Str *ps20 = &s20;
        e->fn(ps30, (char *)o + e->delta);
        func_002EF1C8(ps20, itp, ps30);
        H *ph = &h;
        hString__allocateHandle(ph, ps20);
        if (self != (s32 *)ph) {
            s32 nv = ph->p;
            if (nv) RefCounter__retain(nv);
            if (*self) RefCounter__release(*self);
            *self = nv;
        }
        hStringHandle__destroy(ph, 2);
        {
            Rep *q = (Rep *)ps20->p - 1;
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        {
            Rep *q = (Rep *)ps30->p - 1;
            if (--q->ref == 0) {
                s32 cap = q->cap + 0x10;
                adhoc__deallocateAligned(q, cap, 4, typeInfo__Char()->name);
            }
        }
        hArrayHandle__destroy(&it, 2);
    }
}
