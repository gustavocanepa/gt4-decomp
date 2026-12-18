#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

s32 race__readWordAt0x0Plus0x48_00385BD8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x4C_00385BE8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x40_00385BF8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x44_00385C08(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x50_00385C18(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x54_00385C28(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x70_00385CB8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x74_00385CC8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x78_00385CD8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x7C_00385CE8(s32);                             /* extern */
s32 race__readU8At0x30(s32);                             /* extern */
s32 race__readU8At0x31(s32);                             /* extern */
s32 func_00386030(s32 *, s32, s32);         /* extern */
s32 race__readWordAt0x0Plus0x90_003863D8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x94_003863E8(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x88_00386418(s32);                             /* extern */
s32 race__readWordAt0x0Plus0x8C_00386428(s32);                             /* extern */
void func_0040FC78(s32, f32, f32, f32, f32, s32, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, f32 *, s32 *, s32 *); /* extern */

struct func_00410E60_arg0 {
    s32 unk0;
    char pad4[0x4];
    s32 unk8;
    s32 *unkC;
    char pad10[0x100];
    f32 unk110;
};

void func_00410E60(struct func_00410E60_arg0 *arg0, s32 arg1, f32 fparg0, f32 fparg1, f32 fparg2) {
    s32 sp50;
    s32 sp54;
    s32 sp58;
    s32 sp5C;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    s32 sp6C;
    s32 sp70;
    s32 sp74;
    s32 sp78;
    s32 sp7C;
    s32 sp80;
    f32 temp_f20;
    f32 temp_f20_2;
    s32 temp_fp;
    s32 temp_fp_2;
    s32 temp_s1;
    s32 temp_s1_2;
    s32 temp_s2;
    s32 temp_s2_2;
    s32 temp_s3;
    s32 temp_s3_2;
    s32 temp_s4;
    s32 temp_s4_2;
    s32 temp_s5;
    s32 temp_s5_2;
    s32 temp_s6;
    s32 temp_s6_2;
    s32 temp_s7;
    s32 temp_s7_2;

    sp58 = arg1;
    sp50 = race__readU8At0x30(*arg0->unkC);
    sp54 = race__readU8At0x31(*arg0->unkC);
    temp_f20 = arg0->unk110;
    sp5C = race__readWordAt0x0Plus0x48_00385BD8(arg0->unk0);
    sp60 = race__readWordAt0x0Plus0x40_00385BF8(arg0->unk0);
    sp64 = race__readWordAt0x0Plus0x50_00385C18(arg0->unk0);
    sp68 = race__readWordAt0x0Plus0x90_003863D8(arg0->unk8);
    temp_s7 = race__readWordAt0x0Plus0x70_00385CB8(arg0->unk0);
    temp_s5 = race__readWordAt0x0Plus0x78_00385CD8(arg0->unk0);
    sp6C = race__readWordAt0x0Plus0x88_00386418(arg0->unk8);
    temp_fp = race__readWordAt0x0Plus0x4C_00385BE8(arg0->unk0);
    temp_s6 = race__readWordAt0x0Plus0x44_00385C08(arg0->unk0);
    temp_s4 = race__readWordAt0x0Plus0x54_00385C28(arg0->unk0);
    temp_s3 = race__readWordAt0x0Plus0x94_003863E8(arg0->unk8);
    temp_s2 = race__readWordAt0x0Plus0x74_00385CC8(arg0->unk0);
    temp_s1 = race__readWordAt0x0Plus0x7C_00385CE8(arg0->unk0);
    func_0040FC78(0, fparg0, fparg1, temp_f20, fparg2, arg1, (f32 *)sp5C, (f32 *)sp60, (f32 *)sp64, (f32 *)sp68, (f32 *)temp_s7, (f32 *)temp_s5, (f32 *)sp6C, (f32 *)temp_fp, (f32 *)temp_s6, (f32 *)temp_s4, (f32 *)temp_s3, (f32 *)temp_s2, (f32 *)temp_s1, (f32 *)race__readWordAt0x0Plus0x8C_00386428(arg0->unk8), &sp50, &sp54);
    temp_f20_2 = arg0->unk110;
    sp70 = race__readWordAt0x0Plus0x4C_00385BE8(arg0->unk0);
    sp74 = race__readWordAt0x0Plus0x44_00385C08(arg0->unk0);
    sp78 = race__readWordAt0x0Plus0x54_00385C28(arg0->unk0);
    sp7C = race__readWordAt0x0Plus0x94_003863E8(arg0->unk8);
    sp80 = race__readWordAt0x0Plus0x74_00385CC8(arg0->unk0);
    temp_fp_2 = race__readWordAt0x0Plus0x7C_00385CE8(arg0->unk0);
    temp_s7_2 = race__readWordAt0x0Plus0x8C_00386428(arg0->unk8);
    temp_s6_2 = race__readWordAt0x0Plus0x48_00385BD8(arg0->unk0);
    temp_s5_2 = race__readWordAt0x0Plus0x40_00385BF8(arg0->unk0);
    temp_s4_2 = race__readWordAt0x0Plus0x50_00385C18(arg0->unk0);
    temp_s3_2 = race__readWordAt0x0Plus0x90_003863D8(arg0->unk8);
    temp_s2_2 = race__readWordAt0x0Plus0x70_00385CB8(arg0->unk0);
    temp_s1_2 = race__readWordAt0x0Plus0x78_00385CD8(arg0->unk0);
    func_0040FC78(1, fparg0, fparg1, temp_f20_2, fparg2, sp58, (f32 *)sp70, (f32 *)sp74, (f32 *)sp78, (f32 *)sp7C, (f32 *)sp80, (f32 *)temp_fp_2, (f32 *)temp_s7_2, (f32 *)temp_s6_2, (f32 *)temp_s5_2, (f32 *)temp_s4_2, (f32 *)temp_s3_2, (f32 *)temp_s2_2, (f32 *)temp_s1_2, (f32 *)race__readWordAt0x0Plus0x88_00386418(arg0->unk8), &sp54, &sp50);
    func_00386030(arg0->unkC, 0, sp50);
    func_00386030(arg0->unkC, 1, sp54);
}
