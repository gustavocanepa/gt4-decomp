#include "types.h"

extern "C" void mManagerHandle__destroy(void *arg0, int arg1);
extern "C" void mManager__initHandleFromCast(void *arg0, void *arg1);
extern "C" s32 ui__readWordAt0x20_00213158(s32 arg0);
extern "C" void mUpdateContextHandle__initRetained(s32 *arg0, s32 *arg1);
extern "C" void mUpdateContextHandle__destroy(s32 *arg0, int arg1);
extern "C" void RefCounter__retain(s32 arg0);
extern "C" void RefCounter__release(s32 arg0);

extern "C" void MManager__getUpdateContext(s32 *arg0, void *arg1) {
    s32 buf1[4];
    s32 buf0[4];
    s32 temp;
    s32 newVal;
    s32 oldVal;

    mManager__initHandleFromCast(buf1, arg1);
    s32 *ptemp = &temp;
    temp = ui__readWordAt0x20_00213158(buf1[0]);
    s32 *p0 = buf0;
    mUpdateContextHandle__initRetained(p0, ptemp);
    if (arg0 != p0) {
        newVal = *p0;
        if (newVal != 0) {
            RefCounter__retain(newVal);
        }
        oldVal = *arg0;
        if (oldVal != 0) {
            RefCounter__release(oldVal);
        }
        *arg0 = newVal;
    }
    mUpdateContextHandle__destroy(p0, 2);
    mManagerHandle__destroy(buf1, 2);
}
