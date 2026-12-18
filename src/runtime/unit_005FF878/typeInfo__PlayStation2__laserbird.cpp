#include "types.h"

extern "C" void typeInfo__PlayStation2__hmd();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6248;

extern int D_008A1A60;

extern "C" void *typeInfo__PlayStation2__laserbird(void) {
    if (D_008A1A60 == 0) {
        typeInfo__PlayStation2__hmd();
        func_005BFB68(&D_008A1A60, ((char *)"Q212PlayStation29laserbird"), &D_006D6248);
    }
    return &D_008A1A60;
}
