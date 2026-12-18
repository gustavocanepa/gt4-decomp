#include "types.h"

extern "C" void func_002F7390(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void func_002F6748(s32 *arg0, s32 arg1);

extern "C" void FileIO__script_new(s32 *result) {
    s32 temporaryHandle[4];

    func_002F7390(temporaryHandle, 0);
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
    func_002F6748(temporaryHandle, 2);
}
