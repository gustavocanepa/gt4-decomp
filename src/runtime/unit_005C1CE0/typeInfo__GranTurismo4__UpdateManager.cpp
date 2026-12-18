#include "types.h"

extern "C" void typeInfo__GranTurismo4__GameObjectManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D980;

extern int D_0088D970;

extern "C" void *typeInfo__GranTurismo4__UpdateManager(void) {
    if (D_0088D970 == 0) {
        typeInfo__GranTurismo4__GameObjectManager();
        func_005BFB68(&D_0088D970, ((char *)"Q212GranTurismo413UpdateManager"), &D_0088D980);
    }
    return &D_0088D970;
}
