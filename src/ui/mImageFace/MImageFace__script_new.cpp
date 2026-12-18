#include "types.h"

extern "C" void func_002A1120(void *buf);
extern "C" void func_003285A8(s32 object);
extern "C" void func_003285F8(s32 object);
extern "C" void func_002A0D20(void *handle, s32 flags);

extern "C" void MImageFace__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_002A1120(temporaryHandle);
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
    func_002A0D20(temporaryHandle, 2);
}
