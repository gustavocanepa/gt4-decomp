#include "types.h"

extern "C" void typeInfo__PDISTD__GamePortBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6270;

extern int D_008A1B20;

extern "C" void *typeInfo__PlayStation2__USBGamePort(void) {
    if (D_008A1B20 == 0) {
        typeInfo__PDISTD__GamePortBase();
        func_005BFB68(&D_008A1B20, ((char *)"Q212PlayStation211USBGamePort"), &D_006D6270);
    }
    return &D_008A1B20;
}
