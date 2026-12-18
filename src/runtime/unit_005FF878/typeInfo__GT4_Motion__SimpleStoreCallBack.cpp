#include "types.h"

extern "C" void typeInfo__GT4_Motion__GeometricFlexibleCallBack();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FBD0;

extern int D_0088FB70;

extern "C" void *typeInfo__GT4_Motion__SimpleStoreCallBack(void) {
    if (D_0088FB70 == 0) {
        typeInfo__GT4_Motion__GeometricFlexibleCallBack();
        func_005BFB68(&D_0088FB70, ((char *)"Q210GT4_Motion19SimpleStoreCallBack"), &D_0088FBD0);
    }
    return &D_0088FB70;
}
