#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB10_arg0 {
    char pad0[0xB0];
    f32 unkB0;
};

f32 engine__readFloatAt0xB0(struct func_0044FB10_arg0 *arg0) {
    return arg0->unkB0;
}
