#include "types.h"

extern "C" void typeInfo__GranTurismo4__GameObjectManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D980;

extern int D_0088D990;

extern "C" void *typeInfo__GranTurismo4__RenderManager(void) {
    if (D_0088D990 == 0) {
        typeInfo__GranTurismo4__GameObjectManager();
        func_005BFB68(&D_0088D990, ((char *)"Q212GranTurismo413RenderManager"), &D_0088D980);
    }
    return &D_0088D990;
}
