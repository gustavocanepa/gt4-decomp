#include "types.h"

extern "C" void typeInfo__GT4_Motion__GeometricCallBack();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FBB0;

extern int D_0088FBF0;

extern "C" void *typeInfo__GT4_Motion__LightingCallBack(void) {
    if (D_0088FBF0 == 0) {
        typeInfo__GT4_Motion__GeometricCallBack();
        func_005BFB68(&D_0088FBF0, ((char *)"Q210GT4_Motion16LightingCallBack"), &D_0088FBB0);
    }
    return &D_0088FBF0;
}
