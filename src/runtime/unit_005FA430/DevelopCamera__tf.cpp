#include "types.h"

extern "C" void typeInfo__CameraSys__CameraManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F090;

extern int D_0088F7F0;

extern "C" void *DevelopCamera__tf(void) {
    if (D_0088F7F0 == 0) {
        typeInfo__CameraSys__CameraManager();
        func_005BFB68(&D_0088F7F0, ((char *)"13DevelopCamera"), &D_0088F090);
    }
    return &D_0088F7F0;
}
