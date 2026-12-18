#include "types.h"

extern "C" void func_002FE2E0(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void HInt__dtor(void *handle, s32 flags);

extern "C" void int__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_002FE2E0(temporaryHandle);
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
    HInt__dtor(temporaryHandle, 2);
}
