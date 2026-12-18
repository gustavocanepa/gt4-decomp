#include "types.h"

extern "C" void typeInfo__PlayStation2__IOP__Initialize();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62B0;

extern int D_008A1B70;

extern "C" void *typeInfo__PlayStation2__IOP__InitializeReplace(void) {
    if (D_008A1B70 == 0) {
        typeInfo__PlayStation2__IOP__Initialize();
        func_005BFB68(&D_008A1B70, ((char *)"Q312PlayStation23IOP17InitializeReplace"), &D_006D62B0);
    }
    return &D_008A1B70;
}
