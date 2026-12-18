#include "types.h"

extern "C" void typeInfo__CameraSys__CameraVariable();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F0B0;

extern int D_0088F160;

extern "C" void *typeInfo__CameraSys__CameraAutoFix(void) {
    if (D_0088F160 == 0) {
        typeInfo__CameraSys__CameraVariable();
        func_005BFB68(&D_0088F160, ((char *)"Q29CameraSys13CameraAutoFix"), &D_0088F0B0);
    }
    return &D_0088F160;
}
