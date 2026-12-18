#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB30_arg0 {
    char pad0[0xB8];
    f32 unkB8;
};

f32 engine__readFloatAt0xB8(struct func_0044FB30_arg0 *arg0) {
    return arg0->unkB8;
}
