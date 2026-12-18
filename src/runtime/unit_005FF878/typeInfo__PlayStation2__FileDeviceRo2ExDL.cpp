#include "types.h"

extern "C" void typeInfo__PlayStation2__FileDeviceRo2();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_008A0020;

extern int D_0088FF18;

extern "C" void *typeInfo__PlayStation2__FileDeviceRo2ExDL(void) {
    if (D_0088FF18 == 0) {
        typeInfo__PlayStation2__FileDeviceRo2();
        func_005BFB68(&D_0088FF18, ((char *)"Q212PlayStation217FileDeviceRo2ExDL"), &D_008A0020);
    }
    return &D_0088FF18;
}
