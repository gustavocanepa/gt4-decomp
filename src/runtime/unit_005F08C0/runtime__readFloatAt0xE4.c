#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5200_arg0 {
    char pad0[0xE4];
    f32 unkE4;
};

f32 runtime__readFloatAt0xE4(struct func_005F5200_arg0 *arg0) {
    return arg0->unkE4;
}
