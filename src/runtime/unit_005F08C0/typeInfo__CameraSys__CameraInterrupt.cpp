#include "types.h"

extern "C" void typeInfo__CameraSys__CameraPitIn();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F120;

extern int D_0088F110;

extern "C" void *typeInfo__CameraSys__CameraInterrupt(void) {
    if (D_0088F110 == 0) {
        typeInfo__CameraSys__CameraPitIn();
        func_005BFB68(&D_0088F110, ((char *)"Q29CameraSys15CameraInterrupt"), &D_0088F120);
    }
    return &D_0088F110;
}
