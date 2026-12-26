/* Forward the wheel parameters from the same +0x600 block as func_00364CE0. */
typedef int s32;
typedef float f32;
struct Obj;
extern "C" f32 func_0036A578(Obj *, s32, f32, f32);
extern "C" f32 func_00364D00(char **arg0, s32 i, f32 a, f32 b) {
    return func_0036A578((Obj *)(*arg0 + 0x600), i, a, b);
}
