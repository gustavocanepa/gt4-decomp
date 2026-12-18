#include "types.h"

extern "C" void typeInfo__GranTurismo4__CourseRecordBase();
extern "C" void func_005BFB68(void *a0, void *a1, void *a2);

extern int D_0088FC90;

extern int D_0088FD40;

extern "C" void *func_00602A20(void) {
    if (D_0088FD40 == 0) {
        typeInfo__GranTurismo4__CourseRecordBase();
        func_005BFB68(&D_0088FD40, ((char *)"Q212GranTurismo4t13CourseRecordT1i4"), &D_0088FC90);
    }
    return &D_0088FD40;
}
