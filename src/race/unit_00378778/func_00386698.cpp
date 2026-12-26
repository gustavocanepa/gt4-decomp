/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "race/driver_animation.h"
extern "C" void func_00386698(Shifter *self, int a, int b, int c, int d) {
    self->b[0] = a;
    self->b[1] = b;
    self->b[2] = c;
    self->b[3] = d;
}
