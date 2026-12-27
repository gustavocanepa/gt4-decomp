#ifndef BONE_MATRICES_H
#define BONE_MATRICES_H

/* The bone matrices of the skinned model being drawn. func_004A7B60 copies them to the scratchpad,
 * func_0049D970 loads four at a time into VU0 for the vertex loops. Names are inferred. */

typedef unsigned int bone_u128 __attribute__((mode(TI)));

struct BoneMatrix {
    bone_u128 row[4];
};

/* Part of the graphics state in the scratchpad at 0x70002000.
 *
 * boneCopy starts at 0x70003040, so the rows are 16-byte aligned for lqc2, and 63 matrices fit before the
 * scratchpad ends at 0x70004000. No other code found addresses that range directly. func_003D0BD0 and
 * func_003B12E8 copy 20 matrices (0x500 bytes); func_00428828 copies as many as the model's u16 at +0x2E says,
 * and neither it nor func_004A7B60 checks that number. */
struct BoneState {
    char pad0[0xC30];
    float unkC30;
    const BoneMatrix *bones;    /* 0xC34, null: no skinning, identity */
    char padC38[0x1040 - 0xC38];
    BoneMatrix boneCopy[63];    /* 0x1040, up to the end of the scratchpad */
};

typedef char BoneMatrix_size_check[sizeof(BoneMatrix) == 0x40 ? 1 : -1];
typedef char BoneState_bones_check[(unsigned)&((BoneState *)0)->bones == 0xC34 ? 1 : -1];
typedef char BoneState_end_check[sizeof(BoneState) == 0x2000 ? 1 : -1];
typedef char BoneState_copy_check[(unsigned)&((BoneState *)0)->boneCopy == 0x1040 ? 1 : -1];

/* Sets the matrices without copying them. */
extern "C" void func_004A7B50(const BoneMatrix *bones);
/* Copies n matrices to the scratchpad and makes them current. */
extern "C" void func_004A7B60(const BoneMatrix *src, int n);
/* Loads the four bones numbered at `index` into vf8-vf23; returns the stream after them. */
extern "C" const unsigned char *func_0049D970(const BoneState *state, const unsigned char *index, int);

#endif
