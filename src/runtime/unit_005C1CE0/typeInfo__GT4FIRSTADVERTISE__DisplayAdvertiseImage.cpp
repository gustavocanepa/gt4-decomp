#include "types.h"

extern "C" void typeInfo__GranTurismo4__GameObjectPS2();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D960;

extern int D_0088DA30;

extern "C" void *typeInfo__GT4FIRSTADVERTISE__DisplayAdvertiseImage(void) {
    if (D_0088DA30 == 0) {
        typeInfo__GranTurismo4__GameObjectPS2();
        func_005BFB68(&D_0088DA30, ((char *)"Q217GT4FIRSTADVERTISE21DisplayAdvertiseImage"), &D_0088D960);
    }
    return &D_0088DA30;
}
