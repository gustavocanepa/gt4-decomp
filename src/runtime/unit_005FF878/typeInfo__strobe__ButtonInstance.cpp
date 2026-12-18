#include "types.h"

extern "C" void typeInfo__strobe__PlaceObjectInstance();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6170;

extern int D_0088FEC0;

extern "C" void *typeInfo__strobe__ButtonInstance(void) {
    if (D_0088FEC0 == 0) {
        typeInfo__strobe__PlaceObjectInstance();
        func_005BFB68(&D_0088FEC0, ((char *)"Q26strobe14ButtonInstance"), &D_006D6170);
    }
    return &D_0088FEC0;
}
