#include "types.h"

extern "C" void typeInfo__GranTurismo4__LoadingConfigPS2();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D9D0;

extern int D_0088D9E0;

extern "C" void *typeInfo__GranTurismo4__LoadingConfigPS2FadeBase(void) {
    if (D_0088D9E0 == 0) {
        typeInfo__GranTurismo4__LoadingConfigPS2();
        func_005BFB68(&D_0088D9E0, ((char *)"Q212GranTurismo424LoadingConfigPS2FadeBase"), &D_0088D9D0);
    }
    return &D_0088D9E0;
}
