#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_006119C0_arg0 {
    char pad0[0x34];
    s32 unk34;
};

s32 runtime__maskWordAt0x34With0xF(struct func_006119C0_arg0 *arg0) {
    return arg0->unk34 & 0xF;
}
