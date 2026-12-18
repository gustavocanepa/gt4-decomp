#include "types.h"

extern "C" void typeInfo__PlayStation2__FileDevicePipe();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0089FFE0;

extern int D_008A0010;

extern "C" void *typeInfo__PlayStation2__FileDeviceRo(void) {
    if (D_008A0010 == 0) {
        typeInfo__PlayStation2__FileDevicePipe();
        func_005BFB68(&D_008A0010, ((char *)"Q212PlayStation212FileDeviceRo"), &D_0089FFE0);
    }
    return &D_008A0010;
}
