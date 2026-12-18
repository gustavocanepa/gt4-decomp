#include "types.h"

extern "C" void typeInfo__Serialize__GhostData();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088F870;

extern int D_0088F890;

extern "C" void *typeInfo__Serialize__MaxSpeed(void) {
    if (D_0088F890 == 0) {
        typeInfo__Serialize__GhostData();
        func_005BFB68(&D_0088F890, ((char *)"Q29Serialize8MaxSpeed"), &D_0088F870);
    }
    return &D_0088F890;
}
