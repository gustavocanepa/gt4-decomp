#include "types.h"

extern "C" void mNetConfPS2__allocateHandle_00221E78(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void mNetConfHandle__destroy(void *handle, s32 flags);

extern "C" void MNetConf__script_new(s32 *result) {
    s32 temporaryHandle[4];

    mNetConfPS2__allocateHandle_00221E78(temporaryHandle);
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
    mNetConfHandle__destroy(temporaryHandle, 2);
}
