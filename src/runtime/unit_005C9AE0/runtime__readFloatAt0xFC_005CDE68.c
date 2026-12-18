#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CDE68_arg0 {
    char pad0[0xFC];
    f32 unkFC;
};

f32 runtime__readFloatAt0xFC_005CDE68(struct func_005CDE68_arg0 *arg0) {
    return arg0->unkFC;
}
