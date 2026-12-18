#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB80_arg0 {
    char pad0[0xCC];
    f32 unkCC;
};

f32 engine__readFloatAt0xCC(struct func_0044FB80_arg0 *arg0) {
    return arg0->unkCC;
}
