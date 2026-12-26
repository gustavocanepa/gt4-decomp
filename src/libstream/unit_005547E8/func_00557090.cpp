/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/motion_platform.h"

extern char D_00655290[];
extern char D_0064D240[];
extern "C" void func_00567018(char *, int, char *, int, int);
extern "C" int func_00557090(MotionPlatform *o) {
    if (o->connected == 0) return 0;
    if (o->ready == 0) {
        func_00567018(D_00655290, o->id, D_0064D240, 4, 1);
        return 0;
    }
    return 1;
}
