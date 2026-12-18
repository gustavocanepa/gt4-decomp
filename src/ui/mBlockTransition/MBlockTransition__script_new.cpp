#include "types.h"

extern "C" void func_0027A5E0(void *buf, s32 a, s32 b);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void func_0027A2F0(void *handle, s32 flags);

extern "C" void MBlockTransition__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_0027A5E0(temporaryHandle, 0x20, 0x18);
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
    func_0027A2F0(temporaryHandle, 2);
}
