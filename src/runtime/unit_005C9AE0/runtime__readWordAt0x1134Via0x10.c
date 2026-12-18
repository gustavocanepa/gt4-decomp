#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CC830_arg0_unk10 {
    char pad0[0x1134];
    s32 unk1134;
};
struct func_005CC830_arg0 {
    char pad0[0x10];
    struct func_005CC830_arg0_unk10 *unk10;
};

s32 runtime__readWordAt0x1134Via0x10(struct func_005CC830_arg0 *arg0) {
    return arg0->unk10->unk1134;
}
