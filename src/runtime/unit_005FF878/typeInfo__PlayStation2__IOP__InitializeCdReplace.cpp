#include "types.h"

extern "C" void typeInfo__PlayStation2__IOP__InitializeReplace();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_008A1B70;

extern int D_008A1B60;

extern "C" void *typeInfo__PlayStation2__IOP__InitializeCdReplace(void) {
    if (D_008A1B60 == 0) {
        typeInfo__PlayStation2__IOP__InitializeReplace();
        func_005BFB68(&D_008A1B60, ((char *)"Q312PlayStation23IOP19InitializeCdReplace"), &D_008A1B70);
    }
    return &D_008A1B60;
}
