#include "types.h"

extern "C" void typeInfo__ModelSet2__Callback();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6110;

extern int D_0088F800;

extern "C" void *PitmanCallback__tf(void) {
    if (D_0088F800 == 0) {
        typeInfo__ModelSet2__Callback();
        func_005BFB68(&D_0088F800, ((char *)"14PitmanCallback"), &D_006D6110);
    }
    return &D_0088F800;
}
