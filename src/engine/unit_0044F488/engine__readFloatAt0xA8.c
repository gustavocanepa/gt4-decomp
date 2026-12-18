#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FAF0_arg0 {
    char pad0[0xA8];
    f32 unkA8;
};

f32 engine__readFloatAt0xA8(struct func_0044FAF0_arg0 *arg0) {
    return arg0->unkA8;
}
