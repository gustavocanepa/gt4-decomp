#include "types.h"

extern "C" void hArrayCompare__tf();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D5E30;

extern int D_0088EA20;

extern "C" void *typeInfo__hArray__StringCompare(void) {
    if (D_0088EA20 == 0) {
        hArrayCompare__tf();
        func_005BFB68(&D_0088EA20, ((char *)"Q26hArray13StringCompare"), &D_006D5E30);
    }
    return &D_0088EA20;
}
