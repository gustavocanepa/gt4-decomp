#include "types.h"

extern "C" void typeInfo__GT4MC__File();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D5E98;

extern int D_0088DEB0;

extern "C" void *typeInfo__GT4MC__FileGT4(void) {
    if (D_0088DEB0 == 0) {
        typeInfo__GT4MC__File();
        func_005BFB68(&D_0088DEB0, ((char *)"Q25GT4MC7FileGT4"), &D_006D5E98);
    }
    return &D_0088DEB0;
}
