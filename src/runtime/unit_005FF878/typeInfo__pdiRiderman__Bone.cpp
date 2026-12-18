#include "types.h"

extern "C" void typeInfo__pdiRiderman__EuclidFactor();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6088;

extern int D_0088FAE0;

extern "C" void *typeInfo__pdiRiderman__Bone(void) {
    if (D_0088FAE0 == 0) {
        typeInfo__pdiRiderman__EuclidFactor();
        func_005BFB68(&D_0088FAE0, ((char *)"Q211pdiRiderman4Bone"), &D_006D6088);
    }
    return &D_0088FAE0;
}
