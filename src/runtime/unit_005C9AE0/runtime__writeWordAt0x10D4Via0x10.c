#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC3B0_arg0_unk10 {
    char pad0[0x10D4];
    s32 unk10D4;
};
struct func_005CC3B0_arg0 {
    char pad0[0x10];
    struct func_005CC3B0_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x10D4Via0x10(struct func_005CC3B0_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk10D4 = arg1;
}
