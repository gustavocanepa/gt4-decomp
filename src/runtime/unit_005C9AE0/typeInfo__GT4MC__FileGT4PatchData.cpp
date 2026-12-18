#include "types.h"

extern "C" void typeInfo__GT4MC__FileGT4GameData();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DF00;

extern int D_0088DEC0;

extern "C" void *typeInfo__GT4MC__FileGT4PatchData(void) {
    if (D_0088DEC0 == 0) {
        typeInfo__GT4MC__FileGT4GameData();
        func_005BFB68(&D_0088DEC0, ((char *)"Q25GT4MC16FileGT4PatchData"), &D_0088DF00);
    }
    return &D_0088DEC0;
}
