#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F4EC0_arg0 {
    char pad0[0xCBF8];
    f32 unkCBF8;
};

f32 runtime__readFloatAt0xCBF8(struct func_005F4EC0_arg0 *arg0) {
    return arg0->unkCBF8;
}
