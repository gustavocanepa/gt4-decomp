#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E8428_arg0 {
    char pad0[0x104];
    f32 unk104;
};

f32 runtime__readFloatAt0x104(struct func_005E8428_arg0 *arg0) {
    return arg0->unk104;
}
