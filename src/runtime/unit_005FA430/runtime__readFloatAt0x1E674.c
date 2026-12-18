#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD8D0_arg0 {
    char pad0[0x1E674];
    f32 unk1E674;
};

f32 runtime__readFloatAt0x1E674(struct func_005FD8D0_arg0 *arg0) {
    return arg0->unk1E674;
}
