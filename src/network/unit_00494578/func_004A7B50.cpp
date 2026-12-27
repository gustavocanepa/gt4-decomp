#include "bone_matrices.h"

extern "C" void func_004A7B50(const BoneMatrix *bones) {
    volatile BoneState *state = (volatile BoneState *)0x70002000;
    state->bones = bones;
}
