#include "types.h"

extern "C" void typeInfo__GranTurismo4__GameSerializeBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D60B0;

extern int D_0088FC80;

extern "C" void *typeInfo__GranTurismo4__LicenseRecord(void) {
    if (D_0088FC80 == 0) {
        typeInfo__GranTurismo4__GameSerializeBase();
        func_005BFB68(&D_0088FC80, ((char *)"Q212GranTurismo413LicenseRecord"), &D_006D60B0);
    }
    return &D_0088FC80;
}
