#include "types.h"

extern "C" void typeInfo__PDISTD__ListManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62D8;

extern int D_0088FF28;

extern "C" void *func_0060ABF8(void) {
    if (D_0088FF28 == 0) {
        typeInfo__PDISTD__ListManager();
        func_005BFB68(&D_0088FF28, ((char *)"Q26PDISTDt12ListManagerT1ZQ26PDISTD10FileDevice"), &D_006D62D8);
    }
    return &D_0088FF28;
}
