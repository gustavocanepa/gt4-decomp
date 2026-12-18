#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F51E8_arg0 {
    char pad0[0xC8];
    f32 unkC8;
};

f32 runtime__readFloatAt0xC8(struct func_005F51E8_arg0 *arg0) {
    return arg0->unkC8;
}
