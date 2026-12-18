#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FACC8_arg0 {
    char pad0[0x18];
    s32 unk18;
};

s32 runtime__isNonzeroAt0x18(struct func_005FACC8_arg0 *arg0) {
    return arg0->unk18 != 0;
}
