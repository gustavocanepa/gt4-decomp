#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CCCC8_arg0_unk10 {
    char pad0[0x1178];
    s32 unk1178;
};
struct func_005CCCC8_arg0 {
    char pad0[0x10];
    struct func_005CCCC8_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x1178Via0x10(struct func_005CCCC8_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk1178 = arg1;
}
