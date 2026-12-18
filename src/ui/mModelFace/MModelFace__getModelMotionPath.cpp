#include "types.h"

extern "C" void mModelFaceHandle__destroy(void *arg0, int arg1);
extern "C" void mModelFace__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 ui__add0x2D8ToInput(char *arg0);
extern "C" void hStringHandle__destroy(void *arg0, int arg1);
extern "C" void hString__allocateHandle(void *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MModelFace__getModelMotionPath(s32 *arg0, void *arg1, s32 arg2) {
    char *h[4];
    if (arg2 == 0) {
        s32 buf[4];
        s32 *buf0;
        s32 newVal;
        s32 oldVal;
        s32 v;
        mModelFace__initHandleFromCast(h, arg1);
        v = ui__add0x2D8ToInput(h[0]);
        buf0 = buf;
        hString__allocateHandle(buf0, v);
        if (arg0 != buf0) {
            newVal = buf0[0];
            if (newVal != 0) {
                RefCounter__retain(newVal);
            }
            oldVal = *arg0;
            if (oldVal != 0) {
                RefCounter__release(oldVal);
            }
            *arg0 = newVal;
        }
        hStringHandle__destroy(buf0, 2);
        mModelFaceHandle__destroy(h, 2);
    }
}
