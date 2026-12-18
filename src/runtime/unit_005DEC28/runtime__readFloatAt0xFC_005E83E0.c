#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E83E0_arg0 {
    char pad0[0xFC];
    f32 unkFC;
};

f32 runtime__readFloatAt0xFC_005E83E0(struct func_005E83E0_arg0 *arg0) {
    return arg0->unkFC;
}
