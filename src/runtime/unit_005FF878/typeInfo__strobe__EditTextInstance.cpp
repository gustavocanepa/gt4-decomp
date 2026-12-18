#include "types.h"

extern "C" void typeInfo__strobe__PlaceObjectInstance();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6170;

extern int D_0088FEA0;

extern "C" void *typeInfo__strobe__EditTextInstance(void) {
    if (D_0088FEA0 == 0) {
        typeInfo__strobe__PlaceObjectInstance();
        func_005BFB68(&D_0088FEA0, ((char *)"Q26strobe16EditTextInstance"), &D_006D6170);
    }
    return &D_0088FEA0;
}
