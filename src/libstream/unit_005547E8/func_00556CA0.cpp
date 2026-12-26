/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "libstream/motion_platform.h"

extern "C" MotionPlatform D_008732C0;
extern "C" MotionPlatform *D_0064D210;
extern "C" char D_00655290[];

extern "C" void func_00556D30(MotionPlatform *);
extern "C" void func_005579F0(void *);
extern "C" int func_00556D80(MotionPlatform *);
extern "C" void func_00557818(MotionPlatform *);
extern "C" void func_00565B88(void *, void (*)(MotionPlatform *), MotionPlatform *);
extern "C" void func_00556EA0(MotionPlatform *);

extern "C" MotionPlatform *func_00556CA0(void)
{
    if (!D_0064D210) {
        MotionPlatform *platform = &D_008732C0;
        if (platform)
            func_00556D30(platform);
        D_0064D210 = platform;
        func_005579F0(platform);
        if (func_00556D80(D_0064D210)) {
            func_00565B88(D_00655290, func_00557818, D_0064D210);
            func_00556EA0(D_0064D210);
        }
    }
    return D_0064D210;
}
