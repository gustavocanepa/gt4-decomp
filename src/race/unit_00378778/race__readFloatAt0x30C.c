#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00383C58_arg0 {
    char pad0[0x30C];
    f32 unk30C;
};

f32 race__readFloatAt0x30C(struct func_00383C58_arg0 *arg0) {
    return arg0->unk30C;
}
