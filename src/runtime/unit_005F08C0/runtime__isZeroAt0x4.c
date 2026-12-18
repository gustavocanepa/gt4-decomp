#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F6CF0_arg0 {
    char pad0[0x4];
    s32 unk4;
};

s32 runtime__isZeroAt0x4(struct func_005F6CF0_arg0 *arg0) {
    return arg0->unk4 == 0;
}
