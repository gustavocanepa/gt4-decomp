/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "race/driver_animation.h"
Shifter::Shifter(int *v) : ShifterBase(v), b(v) {
}
