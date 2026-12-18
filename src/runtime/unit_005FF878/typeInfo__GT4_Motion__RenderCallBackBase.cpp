#include "types.h"

extern "C" void typeInfo__GT4_Motion__GeometricCallBack();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FBB0;

extern int D_0088FB40;

extern "C" void *typeInfo__GT4_Motion__RenderCallBackBase(void) {
    if (D_0088FB40 == 0) {
        typeInfo__GT4_Motion__GeometricCallBack();
        func_005BFB68(&D_0088FB40, ((char *)"Q210GT4_Motion18RenderCallBackBase"), &D_0088FBB0);
    }
    return &D_0088FB40;
}
