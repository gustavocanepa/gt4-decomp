#include "types.h"

extern "C" void mGameStats__allocateHandle_0016C278(void *buf);
extern "C" void RefCounter__retain(s32 object);
extern "C" void RefCounter__release(s32 object);
extern "C" void mGameStatsHandle__destroy(void *handle, s32 flags);

extern "C" void MGameStats__script_new(s32 *result) {
    s32 temporaryHandle[4];

    mGameStats__allocateHandle_0016C278(temporaryHandle);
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
    mGameStatsHandle__destroy(temporaryHandle, 2);
}
