#include "types.h"

void func_004A03C0(u8 reset, s32 interlace, s32 mode, s32 field);

void func_004A0398(s32 mode) {
    func_004A03C0(1, 1, mode, 1);
}
