/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/motion_platform.h"
extern "C" int func_00566EA8(void *, int, void *);
extern char D_00655290[];
extern "C" int func_00556D80(MotionPlatform *self) {
    char buf[16];
    return self->connected = (func_00566EA8(D_00655290, self->id, buf) == 0);
}
