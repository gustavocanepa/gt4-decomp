/* Sends a pose given as floats to the motion platform; the source has x and y swapped. */
#include "libstream/motion_platform.h"

extern "C" MotionPlatform *func_00556CA0(void);
extern "C" void func_00556E48(MotionPlatform *self, PlatformPose *pose);

extern "C" void func_0035EDD8(float *v) {
    PlatformPose pose;
    pose.x = v[1];
    pose.y = v[0];
    pose.z = v[2];
    pose.a = v[3];
    pose.b = v[4];
    pose.c = v[5];
    func_00556E48(func_00556CA0(), &pose);
}
