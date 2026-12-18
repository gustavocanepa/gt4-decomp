#include "types.h"

extern "C" void mMemoryCardPlayList__allocateHandle(s32 *arg0, s32 arg1);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void mMemoryCardPlayListHandle__destroy(s32 *arg0, s32 arg1);

extern "C" void MMemoryCardPlayList__script_new(s32 *result) {
    s32 temporaryHandle[4];

    mMemoryCardPlayList__allocateHandle(temporaryHandle, 0);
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
    mMemoryCardPlayListHandle__destroy(temporaryHandle, 2);
}
