#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F51C0_arg0 {
    char pad0[0xB4];
    f32 unkB4;
};

f32 runtime__readFloatAt0xB4_005F51C0(struct func_005F51C0_arg0 *arg0) {
    return arg0->unkB4;
}
