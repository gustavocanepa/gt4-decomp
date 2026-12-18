#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CCD20_arg0_unk10 {
    char pad0[0x1150];
    s32 unk1150;
};
struct func_005CCD20_arg0 {
    char pad0[0x10];
    struct func_005CCD20_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x1150Via0x10(struct func_005CCD20_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk1150 = arg1;
}
