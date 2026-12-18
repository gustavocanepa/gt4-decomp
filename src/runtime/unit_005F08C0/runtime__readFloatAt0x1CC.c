#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F62B0_arg0 {
    char pad0[0x1CC];
    f32 unk1CC;
};

f32 runtime__readFloatAt0x1CC(struct func_005F62B0_arg0 *arg0) {
    return arg0->unk1CC;
}
