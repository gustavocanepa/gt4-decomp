#include "types.h"

extern "C" void typeInfo__PDISTD__InflateBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D62A0;

extern int D_0089FFC0;

extern "C" void *typeInfo__PDISTD__FileExpandPS2Local(void) {
    if (D_0089FFC0 == 0) {
        typeInfo__PDISTD__InflateBase();
        func_005BFB68(&D_0089FFC0, ((char *)"Q26PDISTD18FileExpandPS2Local"), &D_006D62A0);
    }
    return &D_0089FFC0;
}
