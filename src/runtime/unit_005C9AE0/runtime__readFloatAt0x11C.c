#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CD668_arg0 {
    char pad0[0x11C];
    f32 unk11C;
};

f32 runtime__readFloatAt0x11C(struct func_005CD668_arg0 *arg0) {
    return arg0->unk11C;
}
