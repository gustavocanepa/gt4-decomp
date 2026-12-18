#include "types.h"

extern "C" void typeInfo__GranTurismo4__OptionRaceInputDevice();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D60A8;

extern int D_0088FDC0;

extern "C" void *typeInfo__GranTurismo4__OptionRaceInputGTForce(void) {
    if (D_0088FDC0 == 0) {
        typeInfo__GranTurismo4__OptionRaceInputDevice();
        func_005BFB68(&D_0088FDC0, ((char *)"Q212GranTurismo422OptionRaceInputGTForce"), &D_006D60A8);
    }
    return &D_0088FDC0;
}
