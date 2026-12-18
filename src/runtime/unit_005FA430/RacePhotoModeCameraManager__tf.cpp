#include "types.h"

extern "C" void typeInfo__CameraSys__PhotoCameraManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F0A0;

extern int D_0088F7C0;

extern "C" void *RacePhotoModeCameraManager__tf(void) {
    if (D_0088F7C0 == 0) {
        typeInfo__CameraSys__PhotoCameraManager();
        func_005BFB68(&D_0088F7C0, ((char *)"26RacePhotoModeCameraManager"), &D_0088F0A0);
    }
    return &D_0088F7C0;
}
