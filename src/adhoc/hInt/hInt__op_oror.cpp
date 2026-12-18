/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "gt4/hInt.h"

struct RefCounter;
struct VEntry {
    s16 delta;
    s16 pad;
    s32 (*fn)(void *);
};
struct OperandObject {
    char pad0[4];
    VEntry *vtbl;
};
struct OperandHandle {
    OperandObject *obj;
};

static inline s32 toInt(OperandHandle *a) {
    OperandObject *obj = a->obj;
    VEntry *e = obj->vtbl + 11;
    return e->fn((char *)obj + e->delta);
}

extern "C" void adhoc__boxInt(void *arg0, s32 arg1);
extern "C" void HInt__dtor(void *arg0, s32 arg1) throw();
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void hInt__op_oror(hInt *self, s32 *result, s32 *left, s32 argc, OperandHandle *argv) {
    s32 boxedResult[4];
    s32 v = 0;
    if (self->value != 0 || toInt(argv)) {
        v = 1;
    }
    adhoc__boxInt(boxedResult, v);
    if (result != boxedResult) {
        v = boxedResult[0];
        if (v != 0) {
            RefCounter__retain((RefCounter *)v);
        }
        s32 old = *result;
        if (old != 0) {
            RefCounter__release((RefCounter *)old);
        }
        *result = v;
    }
    HInt__dtor(boxedResult, 2);
}
