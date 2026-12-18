#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC118_arg0_unk10 {
    char pad0[0x7C];
    s32 unk7C;
};
struct func_005CC118_arg0 {
    char pad0[0x10];
    struct func_005CC118_arg0_unk10 *unk10;
};

void runtime__writeWordAt0x7CVia0x10(struct func_005CC118_arg0 *arg0, s32 arg1) {
    arg0->unk10->unk7C = arg1;
}
