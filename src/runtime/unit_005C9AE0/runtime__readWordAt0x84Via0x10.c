#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC188_arg0_unk10 {
    char pad0[0x84];
    s32 unk84;
};
struct func_005CC188_arg0 {
    char pad0[0x10];
    struct func_005CC188_arg0_unk10 *unk10;
};

s32 runtime__readWordAt0x84Via0x10(struct func_005CC188_arg0 *arg0) {
    return arg0->unk10->unk84;
}
