#include "types.h"

extern "C" void typeInfo__GT4MC__FileGT4();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DEB0;

extern int D_0088DF00;

extern "C" void *typeInfo__GT4MC__FileGT4GameData(void) {
    if (D_0088DF00 == 0) {
        typeInfo__GT4MC__FileGT4();
        func_005BFB68(&D_0088DF00, ((char *)"Q25GT4MC15FileGT4GameData"), &D_0088DEB0);
    }
    return &D_0088DF00;
}
