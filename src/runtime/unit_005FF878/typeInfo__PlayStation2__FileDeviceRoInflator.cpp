#include "types.h"

extern "C" void typeInfo__RoFS2__Deflated__IInflator();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D61C0;

extern int D_008A0030;

extern "C" void *typeInfo__PlayStation2__FileDeviceRoInflator(void) {
    if (D_008A0030 == 0) {
        typeInfo__RoFS2__Deflated__IInflator();
        func_005BFB68(&D_008A0030, ((char *)"Q212PlayStation220FileDeviceRoInflator"), &D_006D61C0);
    }
    return &D_008A0030;
}
