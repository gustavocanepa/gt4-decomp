#include "race/driver_animation.h"

extern "C" unsigned int *func_00385FA0(void *handle) {
    return &(*(Driver **)handle)->randomSeed;
}
