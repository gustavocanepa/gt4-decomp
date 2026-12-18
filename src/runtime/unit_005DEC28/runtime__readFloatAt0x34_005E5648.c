#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E5648_arg0 {
    char pad0[0x34];
    f32 unk34;
};

f32 runtime__readFloatAt0x34_005E5648(struct func_005E5648_arg0 *arg0) {
    return arg0->unk34;
}
