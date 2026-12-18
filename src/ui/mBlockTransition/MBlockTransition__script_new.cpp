#include "types.h"

extern "C" void mBlockTransition__allocateHandle(void *buf, s32 a, s32 b);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void mBlockTransitionHandle__destroy(void *handle, s32 flags);

extern "C" void MBlockTransition__script_new(s32 *result) {
    s32 temporaryHandle[4];

    mBlockTransition__allocateHandle(temporaryHandle, 0x20, 0x18);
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
    mBlockTransitionHandle__destroy(temporaryHandle, 2);
}
