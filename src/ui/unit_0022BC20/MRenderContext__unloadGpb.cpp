#include "types.h"

struct VEntry_1C0 {
    s16 delta;
    s16 index;
    void (*fn)(void *, void *);
};

struct VObj_1C0 {
    char pad0[4];
    VEntry_1C0 *vtbl;
};

static inline void vcall_1C0(char *o, void *a) {
    VEntry_1C0 *e = &((VObj_1C0 *)o)->vtbl[56];
    e->fn(o + e->delta, a);
}

extern "C" void mRenderContext__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mRenderContextHandle__destroy(void *arg0, int arg1);
extern "C" void hString__initHandleFromCast(void *arg0, void *arg1);
extern "C" u8 *adhoc__add0x10ToInput_00314920(u8 *arg0);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);

extern "C" void MRenderContext__unloadGpb(void *arg0, void *arg1, s32 arg2, void *arg3) {
    s32 buf0[4];
    char *s1;

    mRenderContext__initHandleFromCast(buf0, arg1);
    s1 = *(char **)((char *)buf0[0] + 0x10);
    mRenderContextHandle__destroy(buf0, 2);
    hString__initHandleFromCast(buf0, arg3);
    vcall_1C0(s1, adhoc__add0x10ToInput_00314920((u8 *)buf0[0]));
    hStringHandle__destroy(buf0, 2);
}
