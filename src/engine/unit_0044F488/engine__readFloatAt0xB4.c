#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB20_arg0 {
    char pad0[0xB4];
    f32 unkB4;
};

f32 engine__readFloatAt0xB4(struct func_0044FB20_arg0 *arg0) {
    return arg0->unkB4;
}
