#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CD688_arg0 {
    char pad0[0x114];
    f32 unk114;
};

f32 runtime__readFloatAt0x114(struct func_005CD688_arg0 *arg0) {
    return arg0->unk114;
}
