#include "types.h"

extern "C" void func_0020B588(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void func_0020B340(void *handle, s32 flags);

extern "C" void MFadeActor__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_0020B588(temporaryHandle);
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
    func_0020B340(temporaryHandle, 2);
}
