#include "types.h"

extern "C" void typeInfo__GT4MC__Device();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D5E80;

extern int D_0088DF90;

extern "C" void *typeInfo__GT4MC__DeviceDemo(void) {
    if (D_0088DF90 == 0) {
        typeInfo__GT4MC__Device();
        func_005BFB68(&D_0088DF90, ((char *)"Q25GT4MC10DeviceDemo"), &D_006D5E80);
    }
    return &D_0088DF90;
}
