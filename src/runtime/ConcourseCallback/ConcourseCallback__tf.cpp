#include "types.h"

extern "C" void typeInfo__ModelSet2__Callback();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_006D6110;

extern int D_0088FA50;

extern "C" void *ConcourseCallback__tf(void) {
    if (D_0088FA50 == 0) {
        typeInfo__ModelSet2__Callback();
        func_005BFB68(&D_0088FA50, ((char *)"17ConcourseCallback"), &D_006D6110);
    }
    return &D_0088FA50;
}
