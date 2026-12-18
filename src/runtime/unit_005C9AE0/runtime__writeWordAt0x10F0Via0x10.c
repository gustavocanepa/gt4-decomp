#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC4F8_arg0_unk10 {
    char pad0[0x10F0];
    s32 unk10F0;
};
struct func_005CC4F8_arg0 {
    char pad0[0x10];
    struct func_005CC4F8_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x10F0Via0x10(struct func_005CC4F8_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk10F0 = arg1;
}
