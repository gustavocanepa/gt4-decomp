#include "types.h"

extern "C" void typeInfo__GranTurismo4__LoadingConfigPS2Simple();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D9F0;

extern int D_0088DA10;

extern "C" void *typeInfo__GranTurismo4__LoadingConfigPS2Solid(void) {
    if (D_0088DA10 == 0) {
        typeInfo__GranTurismo4__LoadingConfigPS2Simple();
        func_005BFB68(&D_0088DA10, ((char *)"Q212GranTurismo421LoadingConfigPS2Solid"), &D_0088D9F0);
    }
    return &D_0088DA10;
}
