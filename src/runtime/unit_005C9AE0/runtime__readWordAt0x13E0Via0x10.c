#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CD128_arg0_unk10 {
    char pad0[0x13E0];
    s32 unk13E0;
};
struct func_005CD128_arg0 {
    char pad0[0x10];
    struct func_005CD128_arg0_unk10 *unk10;
};

s32 runtime__readWordAt0x13E0Via0x10(struct func_005CD128_arg0 *arg0) {
    return arg0->unk10->unk13E0;
}
