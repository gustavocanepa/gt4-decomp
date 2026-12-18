/* Script setter set_stand: reads the integer argument (vtable slot 11, +0x58) and stores whether it is non-zero at +0xF8 of the object behind the
 * handle (mPhotoMapWindow__initHandleFromCast fills it, mPhotoMapWindowHandle__destroy with 2 releases it). */
#include "types.h"

struct VEntry_58 { s16 delta; s16 index; s32 (*fn)(void *); };
struct VObj_58 { char pad0[4]; VEntry_58 *vtbl; };
static inline s32 vcall_58(char *o) {
    VEntry_58 *e = &((VObj_58 *)o)->vtbl[11];
    return e->fn(o + e->delta);
}

extern "C" void mPhotoMapWindow__initHandleFromCast(void *arg0, void *selfRef);
extern "C" void mPhotoMapWindowHandle__destroy(void *arg0, s32 selfRef);

extern "C" void MPhotoMapWindow__set_stand(s32 *arg0, void *selfRef, s32 arg2, char **args) {
    s32 handle[4];
    s32 window;
    mPhotoMapWindow__initHandleFromCast(handle, selfRef);
    window = handle[0];
    *(s32 *)((char *)window + 0xF8) = vcall_58((char *)(*(s32 *)(char *)args)) != 0;
    mPhotoMapWindowHandle__destroy(handle, 2);
}
