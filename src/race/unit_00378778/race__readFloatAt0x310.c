#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00383C60_arg0 {
    char pad0[0x310];
    f32 unk310;
};

f32 race__readFloatAt0x310(struct func_00383C60_arg0 *arg0) {
    return arg0->unk310;
}
