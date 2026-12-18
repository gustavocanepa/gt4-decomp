#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD8B0_arg0 {
    char pad0[0x1E66C];
    f32 unk1E66C;
};

f32 runtime__readFloatAt0x1E66C(struct func_005FD8B0_arg0 *arg0) {
    return arg0->unk1E66C;
}
