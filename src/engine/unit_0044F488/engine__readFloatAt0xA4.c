#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FAD0_arg0 {
    char pad0[0xA4];
    f32 unkA4;
};

f32 engine__readFloatAt0xA4(struct func_0044FAD0_arg0 *arg0) {
    return arg0->unkA4;
}
