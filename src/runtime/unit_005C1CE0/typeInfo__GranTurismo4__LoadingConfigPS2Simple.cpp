#include "types.h"

extern "C" void typeInfo__GranTurismo4__LoadingConfigPS2FadeBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088D9E0;

extern int D_0088D9F0;

extern "C" void *typeInfo__GranTurismo4__LoadingConfigPS2Simple(void) {
    if (D_0088D9F0 == 0) {
        typeInfo__GranTurismo4__LoadingConfigPS2FadeBase();
        func_005BFB68(&D_0088D9F0, ((char *)"Q212GranTurismo422LoadingConfigPS2Simple"), &D_0088D9E0);
    }
    return &D_0088D9F0;
}
