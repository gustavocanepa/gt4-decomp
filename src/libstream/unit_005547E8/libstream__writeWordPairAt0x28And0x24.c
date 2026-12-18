/* compiler: ee-gcc2.96-nsa-nosib */
#include "types.h"
#define NULL 0
void *memcpy(void *, const void *, unsigned int);

struct func_00565B98_arg0 {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
};

void libstream__writeWordPairAt0x28And0x24(struct func_00565B98_arg0 *arg0, s32 arg1, s32 arg2) {
    arg0->unk24 = arg1;
    arg0->unk28 = arg2;
}
