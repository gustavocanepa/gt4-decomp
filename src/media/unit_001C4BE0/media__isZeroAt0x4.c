#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_001D16F8_arg0 {
    char pad0[0x4];
    s32 unk4;
};

s32 media__isZeroAt0x4(struct func_001D16F8_arg0 *arg0) {
    return arg0->unk4 == 0;
}
