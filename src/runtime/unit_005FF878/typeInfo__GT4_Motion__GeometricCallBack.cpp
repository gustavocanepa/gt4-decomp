#include "types.h"

extern "C" void typeInfo__GT4_Motion__GeometricCallBackBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FBC0;

extern int D_0088FBB0;

extern "C" void *typeInfo__GT4_Motion__GeometricCallBack(void) {
    if (D_0088FBB0 == 0) {
        typeInfo__GT4_Motion__GeometricCallBackBase();
        func_005BFB68(&D_0088FBB0, ((char *)"Q210GT4_Motion17GeometricCallBack"), &D_0088FBC0);
    }
    return &D_0088FBB0;
}
