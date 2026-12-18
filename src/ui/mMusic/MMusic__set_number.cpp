#include "types.h"

struct VEntry_2C3A28 { s16 delta; s16 index; s32 (*fn)(void *); };
struct Obj_2C3A28 { s32 m0; VEntry_2C3A28 *vtbl; };

extern "C" void mMusic__initHandleFromCast(void *arg0, void *arg1);
extern "C" void mMusicHandle__destroy(void *arg0, s32 arg1);

extern "C" void MMusic__set_number(void *a0, void *a1, s32 a2, Obj_2C3A28 **a3) {
    s32 buf[4];
    if (a2 > 0) {
        mMusic__initHandleFromCast(buf, a1);
        Obj_2C3A28 *obj = *a3;
        char *p = (char *)buf[0] + 0x18;
        VEntry_2C3A28 *e = &obj->vtbl[11];
        s32 r = e->fn((char *)obj + e->delta);
        *(s32 *)(p + 0x8) = r;
        mMusicHandle__destroy(buf, 2);
    }
}
