#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD920_arg0 {
    char pad0[0x1E65C];
    f32 unk1E65C;
};

f32 runtime__readFloatAt0x1E65C(struct func_005FD920_arg0 *arg0) {
    return arg0->unk1E65C;
}
