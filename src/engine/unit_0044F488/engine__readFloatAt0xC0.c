#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB50_arg0 {
    char pad0[0xC0];
    f32 unkC0;
};

f32 engine__readFloatAt0xC0(struct func_0044FB50_arg0 *arg0) {
    return arg0->unkC0;
}
