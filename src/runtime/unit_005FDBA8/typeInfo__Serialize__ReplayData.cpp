#include "types.h"

extern "C" void typeInfo__Serialize__Base();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D60F8;

extern int D_0088F880;

extern "C" void *typeInfo__Serialize__ReplayData(void) {
    if (D_0088F880 == 0) {
        typeInfo__Serialize__Base();
        func_005BFB68(&D_0088F880, ((char *)"Q29Serialize10ReplayData"), &D_006D60F8);
    }
    return &D_0088F880;
}
