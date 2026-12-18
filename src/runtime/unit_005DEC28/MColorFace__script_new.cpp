#include "types.h"

extern "C" void mColorFace__allocateHandle(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void mColorFaceHandle__destroy(void *handle, s32 flags);

extern "C" void MColorFace__script_new(s32 *result) {
    s32 temporaryHandle[4];

    mColorFace__allocateHandle(temporaryHandle);
    if (result != temporaryHandle) {
        s32 newObject = temporaryHandle[0];
        if (newObject != 0) {
            RefCounter__retain(newObject);
        }
        s32 oldObject = *result;
        if (oldObject != 0) {
            RefCounter__release(oldObject);
        }
        *result = newObject;
    }
    mColorFaceHandle__destroy(temporaryHandle, 2);
}
