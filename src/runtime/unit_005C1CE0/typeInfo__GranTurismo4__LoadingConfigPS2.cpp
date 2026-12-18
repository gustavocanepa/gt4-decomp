#include "types.h"

extern "C" void typeInfo__GranTurismo4__LoadingConfig();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D5E18;

extern int D_0088D9D0;

extern "C" void *typeInfo__GranTurismo4__LoadingConfigPS2(void) {
    if (D_0088D9D0 == 0) {
        typeInfo__GranTurismo4__LoadingConfig();
        func_005BFB68(&D_0088D9D0, ((char *)"Q212GranTurismo416LoadingConfigPS2"), &D_006D5E18);
    }
    return &D_0088D9D0;
}
