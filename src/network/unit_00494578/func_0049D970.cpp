/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "bone_matrices.h"
typedef unsigned char u8;

/* One VU0 instruction each (config/asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define VU_LQC2(n, m) __asm__ volatile("lqc2 $vf" #n ", %0" : : "m"(m))
#define VU_MOVE(d, s) __asm__ volatile("vmove.xyzw $vf" #d ", $vf" #s)
#define VU_MR32(d, s) __asm__ volatile("vmr32.xyzw $vf" #d ", $vf" #s)
#define VU_SUB(d, a, b) __asm__ volatile("vsub.xyzw $vf" #d ", $vf" #a ", $vf" #b)
#define VU_ADDW_X(d, a, b) __asm__ volatile("vaddw.x $vf" #d ", $vf" #a ", $vf" #b "w")
#define VU_ADDW_Y(d, a, b) __asm__ volatile("vaddw.y $vf" #d ", $vf" #a ", $vf" #b "w")

/* $vfa..$vfd = the four rows of *mtx (64 bytes, 16-byte aligned). */
#define VU_LOAD_MATRIX(a, b, c, d, mtx) do { \
    const BoneMatrix *_m = (mtx); \
    VU_LQC2(a, _m->row[0]); \
    VU_LQC2(b, _m->row[1]); \
    VU_LQC2(c, _m->row[2]); \
    VU_LQC2(d, _m->row[3]); \
} while (0)

/* $vfa..$vfd = the identity, made from the constant $vf0 = (0, 0, 0, 1). */
#define VU_UNIT_MATRIX(a, b, c, d) do { \
    VU_SUB(b, 0, 0); \
    VU_SUB(a, 0, 0); \
    VU_MR32(c, 0); \
    VU_MOVE(d, 0); \
    VU_ADDW_Y(b, 0, 0); \
    VU_ADDW_X(a, 0, 0); \
} while (0)

/* $vfa..$vfd = $vfe..$vfh. */
#define VU_COPY_MATRIX(a, b, c, d, e, f, g, h) do { \
    VU_MOVE(a, e); \
    VU_MOVE(b, f); \
    VU_MOVE(c, g); \
    VU_MOVE(d, h); \
} while (0)

/* Loads the matrices of the four bones that move the next run of vertices. `index` is the vertex stream, at
 * four one-byte bone numbers; returns the stream after them. Without bones all four are the identity.
 *
 * VU0 registers: out vf8-vf11, vf12-vf15, vf16-vf19, vf20-vf23 (bones 0 to 3, one row each); no VU0 input
 * but the constant vf0; ACC, Q and the other registers are untouched. The callers 0049D580, 0049D728,
 * 0049DB08 and 0049DCB0 keep them live over their vertex loop, where the VU0 microprograms at 0x478, 0x308,
 * 0x460 and 0x2E8 blend each position (and normal) by its four weights in vf1.
 *
 * The callers pass the halfword or byte before the indices as a third argument, which is not used here. */
extern "C" const u8 *func_0049D970(const BoneState *state, const u8 *index, int) {
    int i;

    VU_NOP();
    if (state->bones != 0) {
        i = *index++;
        VU_LOAD_MATRIX(8, 9, 10, 11, &state->bones[i]);
        i = *index++;
        VU_LOAD_MATRIX(12, 13, 14, 15, &state->bones[i]);
        i = *index++;
        VU_LOAD_MATRIX(16, 17, 18, 19, &state->bones[i]);
        i = *index++;
        VU_LOAD_MATRIX(20, 21, 22, 23, &state->bones[i]);
    } else {
        index += 4;
        VU_UNIT_MATRIX(8, 9, 10, 11);
        VU_COPY_MATRIX(12, 13, 14, 15, 8, 9, 10, 11);
        VU_COPY_MATRIX(16, 17, 18, 19, 8, 9, 10, 11);
        VU_COPY_MATRIX(20, 21, 22, 23, 8, 9, 10, 11);
    }
    return index;
}
