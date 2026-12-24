#include "types.h"

struct Arg1 {
    char pad[5];
    u8 unk5;
    u16 unk6;
};

struct Arg0 {
    s32 unk0;
    s32 unk4;
};

extern "C" s32 func_005599D0(void *bank, void *tone) {
    Arg0 *arg0 = (Arg0 *)bank;
    Arg1 *arg1 = (Arg1 *)tone;
    return (((arg1->unk5 << 0x10) | arg1->unk6) << arg0->unk0) + arg0->unk4;
}
