#include "types.h"

extern "C" void typeInfo__CameraSys__CameraVariable();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F0B0;

extern int D_0088F140;

extern "C" void *typeInfo__CameraSys__CameraShot(void) {
    if (D_0088F140 == 0) {
        typeInfo__CameraSys__CameraVariable();
        func_005BFB68(&D_0088F140, ((char *)"Q29CameraSys10CameraShot"), &D_0088F0B0);
    }
    return &D_0088F140;
}
