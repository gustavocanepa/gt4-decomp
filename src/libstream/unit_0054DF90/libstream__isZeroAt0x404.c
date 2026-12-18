#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0054EDA0_arg0 {
    char pad0[0x404];
    s32 unk404;
};

s32 libstream__isZeroAt0x404(struct func_0054EDA0_arg0 *arg0) {
    return arg0->unk404 == 0;
}
