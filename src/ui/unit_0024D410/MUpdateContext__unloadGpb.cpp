#include "types.h"

extern "C" void mUpdateContext__initHandleFromCast(void *, void *);
extern "C" void mUpdateContextHandle__destroy(void *, int);
extern "C" void hString__initHandleFromCast(void *, void *);
extern "C" void hStringHandle__destroy(void *, int);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *);

struct VEntry { short delta; short index; void (*fn)(void *, u8 *); };
struct VObj { char pad0[4]; char *vtbl; };

struct A {
    VObj *p;
    int pad[3];
};
struct B {
    int v[4];
};
static inline u8 *get(B *b) { return (u8 *)b->v[0]; }

extern "C" void MUpdateContext__unloadGpb(void *arg0, void *arg1, int arg2, void *arg3)
{
    A a;
    B b;
    A *pa = &a;
    mUpdateContext__initHandleFromCast(pa, arg1);
    VObj *o = pa->p;
    VEntry *e = (VEntry *)(o->vtbl + 0x1C0);
    char *self = (char *)o + e->delta;
    hString__initHandleFromCast(&b, arg3);
    e->fn(self, adhoc__add0x10ToInput_00314920(get(&b)));
    hStringHandle__destroy(&b, 2);
    mUpdateContextHandle__destroy(pa, 2);
}
