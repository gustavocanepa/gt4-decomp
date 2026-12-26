/* Sends a pose given as floats (source x and y swapped); returns the invalid-leg mask. */
#include "libstream/motion_platform.h"

extern "C" MotionPlatform *func_00556CA0(void);
extern "C" unsigned func_00556E48(MotionPlatform *self, PlatformPose *pose);

extern "C" unsigned func_0035EDD8(float *v) {
    PlatformPose pose;
    pose.x = v[1];
    pose.y = v[0];
    pose.z = v[2];
    pose.a = v[3];
    pose.b = v[4];
    pose.c = v[5];
    return func_00556E48(func_00556CA0(), &pose);
}
