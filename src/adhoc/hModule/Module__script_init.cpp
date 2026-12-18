#include "types.h"

extern "C" void hModule__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hModuleHandle__destroy(void *arg0, int arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);

struct VEntry { s16 delta; s16 index; void (*fn)(void *, void *); };
struct VObj { char pad0[4]; char *vtbl; };

struct A {
    VObj *p;
    int pad[3];
};
struct B {
    int v[4];
};
static inline int get(B *b) { return b->v[0]; }

extern "C" void Module__script_init(void *arg0, void *arg1, int count, void *name)
{
    if (count == 1) {
        A a;
        B b;
        hModule__initHandleFromCast(&a, arg1);
        hString__initHandleFromCast(&b, name);
        VObj *o = a.p;
        VEntry *e = (VEntry *)(o->vtbl + 0x190);
        char *self = (char *)o + e->delta;
        u8 *arg = adhoc__add0x10ToInput_00314920((u8 *)get(&b));
        e->fn(self, arg);
        hStringHandle__destroy(&b, 2);
        hModuleHandle__destroy(&a, 2);
    }
}
