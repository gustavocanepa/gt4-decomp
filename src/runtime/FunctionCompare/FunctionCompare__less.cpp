#include "types.h"

extern "C" void RefHandle__initEmpty_0030BB18(void *h);
extern "C" void RefHandle__destroy_00309378(void *h, s32 flags);
extern "C" void RefCounter__retain(s32 p);
extern "C" void RefCounter__release(s32 p);

struct VObj { char pad0[4]; char *vtbl; };
struct ObjH { char pad0[4]; VObj *handler; };
struct VEntryCall { s16 delta; s16 index; void (*fn)(void *, s32 *, s32, void *); };
struct VEntryB { s16 delta; s16 index; s32 (*fn)(void *); };

struct Value {
    s32 p;
    Value() { RefHandle__initEmpty_0030BB18(this); }
};

static inline void vcall20(VObj *o, s32 *ret, s32 n, void *args) {
    VEntryCall *e = (VEntryCall *)(o->vtbl + 0xA8);
    e->fn((char *)o + e->delta, ret, n, args);
}

static inline s32 vcall58(char *o) {
    VEntryB *e = (VEntryB *)(((VObj *)o)->vtbl + 0x58);
    return e->fn(o + e->delta);
}

/* FunctionCompare__less: FunctionCompare__less. Builds two Values (from arg1 and arg2), a result
   slot, calls the handler (vtable slot 0xA8), tests the returned object's slot 0x58, releases
   the result and the argument list, and returns whether that test was nonzero. */
extern "C" s32 FunctionCompare__less(ObjH *self, Value *arg1, Value *arg2) {
    s32 newVal;
    s32 oldVal;
    s32 r;
    {
        Value args[2];
        s32 ret[4];
        s32 *pr;
        Value *dst;

        dst = args;
        if (dst != arg1) {
            newVal = arg1->p;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = dst->p;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            dst->p = newVal;
        }

        dst = &args[1];
        if (dst != arg2) {
            newVal = arg2->p;
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = dst->p;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            dst->p = newVal;
        }

        pr = ret;
        RefHandle__initEmpty_0030BB18(pr);
        vcall20(self->handler, pr, 2, args);
        r = vcall58((char *)pr[0]) != 0;
        RefHandle__destroy_00309378(pr, 2);

        {
            Value *q = args + 2;
            while (args != q) {
                --q;
                RefHandle__destroy_00309378(q, 2);
            }
        }
    }
    return r;
}
