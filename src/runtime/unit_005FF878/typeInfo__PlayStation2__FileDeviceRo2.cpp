#include "types.h"

extern "C" void typeInfo__PlayStation2__FileDeviceRo();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_008A0010;

extern int D_008A0020;

extern "C" void *typeInfo__PlayStation2__FileDeviceRo2(void) {
    if (D_008A0020 == 0) {
        typeInfo__PlayStation2__FileDeviceRo();
        func_005BFB68(&D_008A0020, ((char *)"Q212PlayStation213FileDeviceRo2"), &D_008A0010);
    }
    return &D_008A0020;
}
