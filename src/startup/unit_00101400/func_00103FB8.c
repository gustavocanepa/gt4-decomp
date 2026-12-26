#include "types.h"
extern s32 D_00618320;
void func_005ADF20(s32 a);
void *func_00578CF0(int align, unsigned size);
void func_00103FB8(void) {
    D_00618320 = 1;
    func_005ADF20(0);
    func_00578CF0(0x80, 0xF0000);
}
