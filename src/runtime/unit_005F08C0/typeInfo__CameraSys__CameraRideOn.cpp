#include "types.h"

extern "C" void typeInfo__CameraSys__CameraOnBoard();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F0C0;

extern int D_0088F0F0;

extern "C" void *typeInfo__CameraSys__CameraRideOn(void) {
    if (D_0088F0F0 == 0) {
        typeInfo__CameraSys__CameraOnBoard();
        func_005BFB68(&D_0088F0F0, ((char *)"Q29CameraSys12CameraRideOn"), &D_0088F0C0);
    }
    return &D_0088F0F0;
}
