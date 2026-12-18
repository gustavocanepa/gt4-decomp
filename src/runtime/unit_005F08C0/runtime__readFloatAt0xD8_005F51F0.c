#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F51F0_arg0 {
    char pad0[0xD8];
    f32 unkD8;
};

f32 runtime__readFloatAt0xD8_005F51F0(struct func_005F51F0_arg0 *arg0) {
    return arg0->unkD8;
}
