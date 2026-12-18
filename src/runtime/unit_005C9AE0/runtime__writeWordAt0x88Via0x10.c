#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC1F8_arg0_unk10 {
    char pad0[0x88];
    s32 unk88;
};
struct func_005CC1F8_arg0 {
    char pad0[0x10];
    struct func_005CC1F8_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x88Via0x10(struct func_005CC1F8_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk88 = arg1;
}
