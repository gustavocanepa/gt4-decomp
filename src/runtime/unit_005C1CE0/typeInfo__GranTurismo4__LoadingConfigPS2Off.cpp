#include "types.h"

extern "C" void typeInfo__GranTurismo4__LoadingConfigPS2();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D9D0;

extern int D_0088DA20;

extern "C" void *typeInfo__GranTurismo4__LoadingConfigPS2Off(void) {
    if (D_0088DA20 == 0) {
        typeInfo__GranTurismo4__LoadingConfigPS2();
        func_005BFB68(&D_0088DA20, ((char *)"Q212GranTurismo419LoadingConfigPS2Off"), &D_0088D9D0);
    }
    return &D_0088DA20;
}
