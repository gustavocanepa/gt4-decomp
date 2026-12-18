#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F62B8_arg0 {
    char pad0[0x1D0];
    f32 unk1D0;
};

f32 runtime__readFloatAt0x1D0(struct func_005F62B8_arg0 *arg0) {
    return arg0->unk1D0;
}
