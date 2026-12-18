#include "types.h"

extern "C" void typeInfo__GranTurismo4__OptionRaceInputDevice();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D60A8;

extern int D_0088FD80;

extern "C" void *typeInfo__GranTurismo4__OptionRaceInputDualShock2(void) {
    if (D_0088FD80 == 0) {
        typeInfo__GranTurismo4__OptionRaceInputDevice();
        func_005BFB68(&D_0088FD80, ((char *)"Q212GranTurismo425OptionRaceInputDualShock2"), &D_006D60A8);
    }
    return &D_0088FD80;
}
