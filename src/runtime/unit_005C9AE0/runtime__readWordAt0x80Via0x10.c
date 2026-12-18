#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC168_arg0_unk10 {
    char pad0[0x80];
    s32 unk80;
};
struct func_005CC168_arg0 {
    char pad0[0x10];
    struct func_005CC168_arg0_unk10 *unk10;
};

s32 runtime__readWordAt0x80Via0x10(struct func_005CC168_arg0 *arg0) {
    return arg0->unk10->unk80;
}
