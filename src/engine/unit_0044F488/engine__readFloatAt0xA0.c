#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FAC0_arg0 {
    char pad0[0xA0];
    f32 unkA0;
};

f32 engine__readFloatAt0xA0(struct func_0044FAC0_arg0 *arg0) {
    return arg0->unkA0;
}
