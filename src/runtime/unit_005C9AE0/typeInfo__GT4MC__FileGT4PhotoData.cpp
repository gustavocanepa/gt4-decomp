#include "types.h"

extern "C" void typeInfo__GT4MC__FileGT4ImplementIcon();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DE90;

extern int D_0088DF30;

extern "C" void *typeInfo__GT4MC__FileGT4PhotoData(void) {
    if (D_0088DF30 == 0) {
        typeInfo__GT4MC__FileGT4ImplementIcon();
        func_005BFB68(&D_0088DF30, ((char *)"Q25GT4MC16FileGT4PhotoData"), &D_0088DE90);
    }
    return &D_0088DF30;
}
