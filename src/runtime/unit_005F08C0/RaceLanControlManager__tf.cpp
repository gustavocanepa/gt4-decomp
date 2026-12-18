#include "types.h"

extern "C" void typeInfo__PDISTD__ControlManagerLanBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_008A1AB0;

extern int D_0088EFB0;

extern "C" void *RaceLanControlManager__tf(void) {
    if (D_0088EFB0 == 0) {
        typeInfo__PDISTD__ControlManagerLanBase();
        func_005BFB68(&D_0088EFB0, ((char *)"21RaceLanControlManager"), &D_008A1AB0);
    }
    return &D_0088EFB0;
}
