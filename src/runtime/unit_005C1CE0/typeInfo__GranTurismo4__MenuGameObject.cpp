#include "types.h"

extern "C" void typeInfo__GranTurismo4__GameObjectPS2();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D960;

extern int D_0088DA40;

extern "C" void *typeInfo__GranTurismo4__MenuGameObject(void) {
    if (D_0088DA40 == 0) {
        typeInfo__GranTurismo4__GameObjectPS2();
        func_005BFB68(&D_0088DA40, ((char *)"Q212GranTurismo414MenuGameObject"), &D_0088D960);
    }
    return &D_0088DA40;
}
