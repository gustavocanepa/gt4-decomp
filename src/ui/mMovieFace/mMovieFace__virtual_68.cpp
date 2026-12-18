#include "types.h"

struct Obj {
    char pad0[0x114];
    s32 h;
};

extern "C" void RefHandle__initRetained_0021D7F8(void *arg0, s32 *arg1);
extern "C" void RefHandle__destroy_0021D828(void *arg0, int arg1);
extern "C" void mImageFace__virtual_68(Obj *self);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void mMovieFace__virtual_68(Obj *self) {
    s32 buf[4];
    s32 zero;
    s32 *dst;
    s32 newVal;
    s32 oldVal;
    mImageFace__virtual_68(self);
    zero = 0;
    RefHandle__initRetained_0021D7F8(buf, &zero);
    dst = &self->h;
    if (dst != buf) {
        newVal = buf[0];
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *dst;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *dst = newVal;
    }
    RefHandle__destroy_0021D828(buf, 2);
}
