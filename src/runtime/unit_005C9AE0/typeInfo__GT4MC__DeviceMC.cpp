#include "types.h"

extern "C" void typeInfo__GT4MC__Device();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D5E80;

extern int D_0088DF80;

extern "C" void *typeInfo__GT4MC__DeviceMC(void) {
    if (D_0088DF80 == 0) {
        typeInfo__GT4MC__Device();
        func_005BFB68(&D_0088DF80, ((char *)"Q25GT4MC8DeviceMC"), &D_006D5E80);
    }
    return &D_0088DF80;
}
