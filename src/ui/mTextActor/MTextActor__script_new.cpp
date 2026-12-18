#include "types.h"

extern "C" void func_002E3D88(void *buf);
extern "C" void func_003285A8(s32 object);
extern "C" void func_003285F8(s32 object);
extern "C" void func_002E3B68(void *handle, s32 flags);

extern "C" void MTextActor__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_002E3D88(temporaryHandle);
    if (result != temporaryHandle) {
        s32 newObject = temporaryHandle[0];
        if (newObject != 0) {
            func_003285A8(newObject);
        }
        s32 oldObject = *result;
        if (oldObject != 0) {
            func_003285F8(oldObject);
        }
        *result = newObject;
    }
    func_002E3B68(temporaryHandle, 2);
}
