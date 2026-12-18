#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F7798_arg0 {
    char pad0[0x58];
    s32 unk58;
};

s32 runtime__testBit10At0x58(struct func_005F7798_arg0 *arg0) {
    return ((s32) arg0->unk58 >> 0xA) & 1;
}
