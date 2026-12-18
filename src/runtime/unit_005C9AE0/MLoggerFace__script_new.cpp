#include "types.h"

extern "C" void func_001BC728(void *buf);
extern "C" void func_003285A8(s32 object);
extern "C" void func_003285F8(s32 object);
extern "C" void func_001BC5F8(void *handle, s32 flags);

extern "C" void MLoggerFace__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_001BC728(temporaryHandle);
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
    func_001BC5F8(temporaryHandle, 2);
}
