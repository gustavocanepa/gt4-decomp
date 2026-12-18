#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC310_arg0_unk10 {
    char pad0[0x10C0];
    s32 unk10C0;
};
struct func_005CC310_arg0 {
    char pad0[0x10];
    struct func_005CC310_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x10C0Via0x10(struct func_005CC310_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk10C0 = arg1;
}
