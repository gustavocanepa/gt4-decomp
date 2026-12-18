#include "types.h"

struct Vec3 {
    f32 x, y, z;
};

extern Vec3 D_00621500;
extern f32 D_0062150C;
extern "C" void pglFogColor(f32, f32, f32);

extern "C" void func_00397E98(void) {
    f32 s = D_0062150C;
    pglFogColor(D_00621500.x * s, D_00621500.y * s, D_00621500.z * s);
}
