/* compiler: ee-gcc2.96-no-strict-aliasing */
/* Pushes the matrix, then the two vectors multiplied by `scale`, onto the downward-growing stack at
 * state->top, and sets up the DMA tag and VIF UNPACK command that send the six quadwords. */
typedef unsigned int u32;
typedef unsigned int u128 __attribute__((mode(TI)));

/* One VU0 instruction each (config/asm_vu0.txt). */
#define VU_NOP() __asm__ volatile("vnop")
#define VU_LQC2(n, m) __asm__ volatile("lqc2 $vf" #n ", %0" : : "m"(m))
#define VU_SQC2(n, m) __asm__ volatile("sqc2 $vf" #n ", %0" : "=m"(m))
#define VU_MUL(d, a, b) __asm__ volatile("vmul.xyzw $vf" #d ", $vf" #a ", $vf" #b)

/* Field names are inferred. */
struct State {
    char pad0[0x18];
    u32 qwc;
    char pad1C[0x30 - 0x1C];
    u32 tag[4];
    char pad40[0x1FC - 0x40];
    u128 *top;
    char pad200[0xB20 - 0x200];
    u128 matrix[4];
    char padB60[0xBA0 - 0xB60];
    u128 scale;
    u128 vectors[2];
};

extern "C" void func_0049F170(State *s) {
    s->top -= 6;
    u128 *p = s->top;
    VU_NOP();
    VU_LQC2(5, s->vectors[0]);
    VU_LQC2(6, s->vectors[1]);
    VU_LQC2(7, s->scale);
    VU_LQC2(1, s->matrix[0]);
    VU_LQC2(2, s->matrix[1]);
    VU_LQC2(3, s->matrix[2]);
    VU_LQC2(4, s->matrix[3]);
    VU_MUL(5, 5, 7);
    VU_MUL(6, 6, 7);
    VU_SQC2(1, p[0]);
    VU_SQC2(2, p[1]);
    VU_SQC2(3, p[2]);
    VU_SQC2(4, p[3]);
    VU_SQC2(5, p[4]);
    VU_SQC2(6, p[5]);
    u32 addr = (u32)p & 0x0FFFFFFF;
    u32 size = 0x215;
    u32 tag = 0x30000006;
    u32 command = 0x6C06C0C9;
    s->tag[3] = command;
    s->qwc = size;
    s->tag[0] = tag;
    s->tag[1] = addr;
    s->tag[2] = 0;
}
