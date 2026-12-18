#include "types.h"

extern "C" void typeInfo__PDIUSB__udev();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6280;

extern int D_008A1B30;

extern "C" void *typeInfo__PDIUSB__userial(void) {
    if (D_008A1B30 == 0) {
        typeInfo__PDIUSB__udev();
        func_005BFB68(&D_008A1B30, ((char *)"Q26PDIUSB7userial"), &D_006D6280);
    }
    return &D_008A1B30;
}
