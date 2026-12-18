#include "types.h"

extern "C" void typeInfo__Serialize__Base();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D60F8;

extern int D_0088F870;

extern "C" void *typeInfo__Serialize__GhostData(void) {
    if (D_0088F870 == 0) {
        typeInfo__Serialize__Base();
        func_005BFB68(&D_0088F870, ((char *)"Q29Serialize9GhostData"), &D_006D60F8);
    }
    return &D_0088F870;
}
