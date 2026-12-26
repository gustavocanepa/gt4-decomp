/* Moves the platform to a pose and returns the invalid-leg mask (zero if not ready). */
#include "libstream/motion_platform.h"

int func_00557090(struct MotionPlatform *self);
void func_005570E0(struct MotionPlatform *self, struct PlatformPose *pose, int *out);
unsigned func_00557728(struct MotionPlatform *self, int *ids);

unsigned func_00556E48(struct MotionPlatform *self, struct PlatformPose *pose) {
    int values[6];
    if (func_00557090(self) != 0) {
        func_005570E0(self, pose, values);
        return func_00557728(self, values);
    }
    return 0;
}
