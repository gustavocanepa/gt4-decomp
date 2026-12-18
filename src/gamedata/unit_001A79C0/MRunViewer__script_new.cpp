#include "types.h"

struct RefCounter;

extern s32 D_00622D50;

extern "C" void mRunViewerHandle__destroy(void *arg0, int arg1);
extern "C" void func_001A79C0(void *arg0, void *arg1);
extern "C" void RefCounter__retain(RefCounter *p);
extern "C" void RefCounter__release(RefCounter *p);

extern "C" void MRunViewer__script_new(s32 *result) {
    s32 temporaryHandle[4];

    s32 v = D_00622D50;
    if (v != 0) {
        func_001A79C0(temporaryHandle, (void *)v);
        if (result != temporaryHandle) {
            s32 newObject = temporaryHandle[0];
            if (newObject != 0) {
                RefCounter__retain((RefCounter *)newObject);
            }
            s32 oldObject = *result;
            if (oldObject != 0) {
                RefCounter__release((RefCounter *)oldObject);
            }
            *result = newObject;
        }
        mRunViewerHandle__destroy(temporaryHandle, 2);
    }
}
