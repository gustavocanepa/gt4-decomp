#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CD188_arg0_unk10 {
    char pad0[0x13EC];
    s32 unk13EC;
};
struct func_005CD188_arg0 {
    char pad0[0x10];
    struct func_005CD188_arg0_unk10 *unk10;
};

s32 runtime__readWordAt0x13ECVia0x10(struct func_005CD188_arg0 *arg0) {
    return arg0->unk10->unk13EC;
}
