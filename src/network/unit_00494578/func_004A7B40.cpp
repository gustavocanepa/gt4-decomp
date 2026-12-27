#include "types.h"
#include "bone_matrices.h"

extern "C" void func_004A7B40(f32 fparg0) {
    volatile BoneState *state = (volatile BoneState *)0x70002000;
    state->unkC30 = fparg0;
}

extern "C" void func_004A7B50(const BoneMatrix *bones) {
    volatile BoneState *state = (volatile BoneState *)0x70002000;
    state->bones = bones;
}
