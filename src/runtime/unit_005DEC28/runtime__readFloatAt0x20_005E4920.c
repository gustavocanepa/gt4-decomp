#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E4920_arg0 {
    char pad0[0x20];
    f32 unk20;
};

f32 runtime__readFloatAt0x20_005E4920(struct func_005E4920_arg0 *arg0) {
    return arg0->unk20;
}
