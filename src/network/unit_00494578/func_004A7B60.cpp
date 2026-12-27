#include "spr.h"
#include "bone_matrices.h"

extern "C" void *func_005A4724(void *, const void *, unsigned);

extern "C" void func_004A7B60(const BoneMatrix *src, int n) {
    BoneState *state = (BoneState *)spr_base();
    BoneMatrix *dest = state->boneCopy;
    state->bones = dest;
    return (void)func_005A4724(dest, src, n << 6);
}
