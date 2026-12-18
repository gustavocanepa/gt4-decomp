#include "types.h"

extern "C" void typeInfo__CameraSys__CameraManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F090;

extern int D_0088F0A0;

extern "C" void *typeInfo__CameraSys__PhotoCameraManager(void) {
    if (D_0088F0A0 == 0) {
        typeInfo__CameraSys__CameraManager();
        func_005BFB68(&D_0088F0A0, ((char *)"Q29CameraSys18PhotoCameraManager"), &D_0088F090);
    }
    return &D_0088F0A0;
}
