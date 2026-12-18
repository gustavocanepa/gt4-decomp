#include "types.h"

struct RefCounter;

struct VEntry { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj { char pad0[4]; char *vtbl; };
static inline s32 vcall(char *o) {
    VEntry *e = (VEntry *)(((VObj *)o)->vtbl + 0x58);
    return e->fn(o + e->delta);
}

extern "C" void hArrayElementHandle__destroy(void *arg0, int arg1);
extern "C" void hArrayElement__allocateHandle(void *arg0, void *arg1, void *arg2);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void hArray__op_elem(void *a0, s32 *result, s32 a2, s32 a3, char **other) {
    s32 buf[4];
    s32 v = vcall(*other);
    hArrayElement__allocateHandle(buf, (void *)a2, (void *)v);
    if (result != buf) {
        s32 newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain((RefCounter *)newVal);
        }
        s32 oldVal = *result;
        if (oldVal != 0) {
            RefCounter__release((RefCounter *)oldVal);
        }
        *result = newVal;
    }
    hArrayElementHandle__destroy(buf, 2);
}
