#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E5CC0_arg0 {
    char pad0[0x134];
    f32 unk134;
};

f32 runtime__readFloatAt0x134(struct func_005E5CC0_arg0 *arg0) {
    return arg0->unk134;
}
