#include "types.h"

extern "C" void typeInfo__GT4MC__FileGT4PhotoData();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DF30;

extern int D_0088DF40;

extern "C" void *typeInfo__GT4MC__FileGT4PictureData(void) {
    if (D_0088DF40 == 0) {
        typeInfo__GT4MC__FileGT4PhotoData();
        func_005BFB68(&D_0088DF40, ((char *)"Q25GT4MC18FileGT4PictureData"), &D_0088DF30);
    }
    return &D_0088DF40;
}
