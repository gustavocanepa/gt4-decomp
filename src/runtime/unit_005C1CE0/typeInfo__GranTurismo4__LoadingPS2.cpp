#include "types.h"

extern "C" void typeInfo__GranTurismo4__Loading();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DA50;

extern int D_0088D9B0;

extern "C" void *typeInfo__GranTurismo4__LoadingPS2(void) {
    if (D_0088D9B0 == 0) {
        typeInfo__GranTurismo4__Loading();
        func_005BFB68(&D_0088D9B0, ((char *)"Q212GranTurismo410LoadingPS2"), &D_0088DA50);
    }
    return &D_0088D9B0;
}
