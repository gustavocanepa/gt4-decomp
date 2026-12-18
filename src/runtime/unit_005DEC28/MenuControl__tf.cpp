#include "types.h"

extern "C" void typeInfo__PDISTD__ControlBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6278;

extern int D_0088E420;

extern "C" void *MenuControl__tf(void) {
    if (D_0088E420 == 0) {
        typeInfo__PDISTD__ControlBase();
        func_005BFB68(&D_0088E420, ((char *)"11MenuControl"), &D_006D6278);
    }
    return &D_0088E420;
}
