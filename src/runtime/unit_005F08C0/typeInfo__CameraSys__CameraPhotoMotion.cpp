#include "types.h"

extern "C" void typeInfo__CameraSys__CameraPhotoBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FA30;

extern int D_0088F1A0;

extern "C" void *typeInfo__CameraSys__CameraPhotoMotion(void) {
    if (D_0088F1A0 == 0) {
        typeInfo__CameraSys__CameraPhotoBase();
        func_005BFB68(&D_0088F1A0, ((char *)"Q29CameraSys17CameraPhotoMotion"), &D_0088FA30);
    }
    return &D_0088F1A0;
}
