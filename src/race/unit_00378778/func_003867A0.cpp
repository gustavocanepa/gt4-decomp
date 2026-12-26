#include "types.h"

extern "C" void func_004071D8(s32 arg0, f32 fparg0);
extern "C" float *func_00407208(float *, const float *);

extern "C" void func_003867A0(s32 arg0, f32 fparg0) {
    s8 pad[0x100];
    s8 sp100[0x100];
    s32 temp_s0 = arg0;
    s32 temp_s2 = temp_s0 + 0x160;
    s32 temp_s1 = (s32)sp100;

    func_004071D8(temp_s1, fparg0);
    func_00407208((float *)temp_s2, (const float *)temp_s1);
    temp_s0 += 0x260;
    func_004071D8(temp_s1, fparg0);
    func_00407208((float *)temp_s0, (const float *)temp_s1);
}
