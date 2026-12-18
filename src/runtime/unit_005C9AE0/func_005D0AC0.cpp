#include "types.h"

extern "C" void typeInfo__PDISTD__ListManager();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62D8;

extern int D_0088DE30;

extern "C" void *func_005D0AC0(void) {
    if (D_0088DE30 == 0) {
        typeInfo__PDISTD__ListManager();
        func_005BFB68(&D_0088DE30, ((char *)"Q26PDISTDt12ListManagerT1Z9EyeToyPS2"), &D_006D62D8);
    }
    return &D_0088DE30;
}
