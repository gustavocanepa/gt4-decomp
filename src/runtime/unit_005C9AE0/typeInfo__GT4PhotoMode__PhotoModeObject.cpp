#include "types.h"

extern "C" void typeInfo__GranTurismo4__MenuGameObject();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DA40;

extern int D_0088DE60;

extern "C" void *typeInfo__GT4PhotoMode__PhotoModeObject(void) {
    if (D_0088DE60 == 0) {
        typeInfo__GranTurismo4__MenuGameObject();
        func_005BFB68(&D_0088DE60, ((char *)"Q212GT4PhotoMode15PhotoModeObject"), &D_0088DA40);
    }
    return &D_0088DE60;
}
