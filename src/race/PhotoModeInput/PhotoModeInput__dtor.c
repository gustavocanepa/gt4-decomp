#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

extern char PhotoModeInput__vtable[];
struct RaceInputLan {
    char unk_0[0xC8];
    void * unkC8;
    char unk_CC[0x4];
    void * unkD0;
    char unk_D4[0x70];
    s32 unk144;
    s32 unk148;
    s32 unk14C;
    char unk_150[0x44];
    s32 unk194;
    s32 unk198;
    s32 unk19C;
    char unk_1A0[0x24];
    s32 unk1C4;
    s32 unk1C8;
    s32 unk1CC;
    s32 unk1D0;
    s32 unk1D4;
    s32 unk1D8;
    s32 unk1DC;
    s32 unk1E0;
};
s32 func_005C1628(struct RaceInputLan *);       /* extern */

void PhotoModeInput__dtor(struct RaceInputLan *self, s32 deleteFlags) {
    self->unkD0 = (void *)(s32)PhotoModeInput__vtable;
    func_0055F738(self, 0);
    if (deleteFlags & 1) {
        func_005C1628(self);
    }
}
