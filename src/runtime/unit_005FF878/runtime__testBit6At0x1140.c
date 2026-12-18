#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00601E78_arg0 {
    char pad0[0x1140];
    s32 unk1140;
};

s32 runtime__testBit6At0x1140(struct func_00601E78_arg0 *arg0) {
    return ((s32) arg0->unk1140 >> 6) & 1;
}
