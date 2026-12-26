#include "libstream/motion_platform.h"

extern "C" void func_00557838(MotionPlatform *self);

/* Data callback of the platform's port. */
extern "C" void func_00557818(void *argument)
{
    func_00557838((MotionPlatform *)argument);
}
