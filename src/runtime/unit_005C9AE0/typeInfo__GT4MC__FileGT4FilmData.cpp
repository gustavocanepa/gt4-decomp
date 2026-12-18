#include "types.h"

extern "C" void typeInfo__GT4MC__FileGT4PhotoData();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088DF30;

extern int D_0088DF20;

extern "C" void *typeInfo__GT4MC__FileGT4FilmData(void) {
    if (D_0088DF20 == 0) {
        typeInfo__GT4MC__FileGT4PhotoData();
        func_005BFB68(&D_0088DF20, ((char *)"Q25GT4MC15FileGT4FilmData"), &D_0088DF30);
    }
    return &D_0088DF20;
}
