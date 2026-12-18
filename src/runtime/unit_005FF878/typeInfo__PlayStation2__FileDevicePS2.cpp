#include "types.h"

extern "C" void typeInfo__PDISTD__FileDevice();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D61A0;

extern int D_0088FEF8;

extern "C" void *typeInfo__PlayStation2__FileDevicePS2(void) {
    if (D_0088FEF8 == 0) {
        typeInfo__PDISTD__FileDevice();
        func_005BFB68(&D_0088FEF8, ((char *)"Q212PlayStation213FileDevicePS2"), &D_006D61A0);
    }
    return &D_0088FEF8;
}
