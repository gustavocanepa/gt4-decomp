#include "types.h"

extern "C" void typeInfo__GranTurismo4__CourseRecordBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FC90;

extern int D_0088FD50;

extern "C" void *func_00602968(void) {
    if (D_0088FD50 == 0) {
        typeInfo__GranTurismo4__CourseRecordBase();
        func_005BFB68(&D_0088FD50, ((char *)"Q212GranTurismo4t13CourseRecordT1i_128_"), &D_0088FC90);
    }
    return &D_0088FD50;
}
