#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E5CB0_arg0 {
    char pad0[0x130];
    f32 unk130;
};

f32 runtime__readFloatAt0x130(struct func_005E5CB0_arg0 *arg0) {
    return arg0->unk130;
}
