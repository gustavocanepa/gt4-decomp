#include "types.h"

extern "C" void typeInfo__pdiRiderman__Bone();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FAE0;

extern int D_0088FAF0;

extern "C" void *typeInfo__pdiRiderman__StickBone(void) {
    if (D_0088FAF0 == 0) {
        typeInfo__pdiRiderman__Bone();
        func_005BFB68(&D_0088FAF0, ((char *)"Q211pdiRiderman9StickBone"), &D_0088FAE0);
    }
    return &D_0088FAF0;
}
