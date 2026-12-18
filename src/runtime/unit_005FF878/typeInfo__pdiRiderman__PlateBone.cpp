#include "types.h"

extern "C" void typeInfo__pdiRiderman__StickBone();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FAF0;

extern int D_0088FB00;

extern "C" void *typeInfo__pdiRiderman__PlateBone(void) {
    if (D_0088FB00 == 0) {
        typeInfo__pdiRiderman__StickBone();
        func_005BFB68(&D_0088FB00, ((char *)"Q211pdiRiderman9PlateBone"), &D_0088FAF0);
    }
    return &D_0088FB00;
}
