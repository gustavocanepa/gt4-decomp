#include "types.h"

extern "C" void hArray__allocateHandle_002EFBF0(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void hArrayHandle__destroy(void *handle, s32 flags);

extern "C" void Array__script_new(s32 *result) {
    s32 temporaryHandle[4];

    hArray__allocateHandle_002EFBF0(temporaryHandle);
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
    hArrayHandle__destroy(temporaryHandle, 2);
}
