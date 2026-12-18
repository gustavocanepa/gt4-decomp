#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E7AB0_arg0 {
    char pad0[0x24];
    s32 unk24;
};

s32 runtime__maskWordAt0x24With0xF_005E7AB0(struct func_005E7AB0_arg0 *arg0) {
    return arg0->unk24 & 0xF;
}
