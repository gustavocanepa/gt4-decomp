#include "types.h"

extern "C" void typeInfo__GT4Model__CarParamSponsor();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern char D_006A32C8[];
extern int D_006D5E50;

extern int D_0088F850;

extern "C" void *typeInfo__19RaceCarParamSponsor(void) {
    if (D_0088F850 == 0) {
        typeInfo__GT4Model__CarParamSponsor();
        func_005BFB68(&D_0088F850, D_006A32C8, &D_006D5E50);
    }
    return &D_0088F850;
}
