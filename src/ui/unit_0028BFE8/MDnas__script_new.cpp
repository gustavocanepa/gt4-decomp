#include "types.h"

extern "C" void func_0028BFE8(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void func_0028BD50(void *handle, s32 flags);

extern "C" void MDnas__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_0028BFE8(temporaryHandle);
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
    func_0028BD50(temporaryHandle, 2);
}
