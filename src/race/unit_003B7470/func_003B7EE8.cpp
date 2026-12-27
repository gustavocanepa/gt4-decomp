#include "types.h"

struct World;
struct Vec3;

extern "C" s32 func_004980A0(f32 arg0, f32 arg1);

/* Only `size` is read. func_003B7B70, the caller, loads all four arguments. */
extern "C" int func_003B7EE8(World *world, Vec3 *screen, f32 size, f32 unused)
{
    return func_004980A0(size + size, 10.0f) != 0;
}
