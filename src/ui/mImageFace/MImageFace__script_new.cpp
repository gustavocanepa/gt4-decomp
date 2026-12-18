#include "types.h"

extern "C" void mImageFace__allocateHandle(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void mImageFaceHandle__destroy(void *handle, s32 flags);

extern "C" void MImageFace__script_new(s32 *result) {
    s32 temporaryHandle[4];

    mImageFace__allocateHandle(temporaryHandle);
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
    mImageFaceHandle__destroy(temporaryHandle, 2);
}
