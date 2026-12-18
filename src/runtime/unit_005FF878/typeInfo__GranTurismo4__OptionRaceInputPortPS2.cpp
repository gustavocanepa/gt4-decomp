#include "types.h"

extern "C" void typeInfo__GranTurismo4__OptionRaceInputPort();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D60A0;

extern int D_0088FDE0;

extern "C" void *typeInfo__GranTurismo4__OptionRaceInputPortPS2(void) {
    if (D_0088FDE0 == 0) {
        typeInfo__GranTurismo4__OptionRaceInputPort();
        func_005BFB68(&D_0088FDE0, ((char *)"Q212GranTurismo422OptionRaceInputPortPS2"), &D_006D60A0);
    }
    return &D_0088FDE0;
}
