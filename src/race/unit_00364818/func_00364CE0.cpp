/* Steering angle of a wheel (func_003F7CA8), for the parameter block at +0x600 of the object that arg0 points to. */
typedef int s32;
typedef float f32;

struct SteeringParam;
extern "C" f32 func_003F7CA8(f32 angle, f32, SteeringParam *param, s32 i);

extern "C" f32 func_00364CE0(char **arg0, s32 i, f32 angle, f32 unused) {
    return func_003F7CA8(angle, unused, (SteeringParam *)(*arg0 + 0x600), i);
}
