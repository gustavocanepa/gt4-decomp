#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E40B0_arg0 {
    char pad0[0x38];
    f32 unk38;
};

f32 runtime__readFloatAt0x38_005E40B0(struct func_005E40B0_arg0 *arg0) {
    return arg0->unk38;
}
