#include "types.h"

extern "C" void hFileIO__allocateHandle(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void hFileIOHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void FileIO__script_new(s32 *result) {
    s32 temporaryHandle[4];

    hFileIO__allocateHandle(temporaryHandle, 0);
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
    hFileIOHandle__destroy(temporaryHandle, 2);
}
