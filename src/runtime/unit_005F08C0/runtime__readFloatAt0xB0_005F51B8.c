#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F51B8_arg0 {
    char pad0[0xB0];
    f32 unkB0;
};

f32 runtime__readFloatAt0xB0_005F51B8(struct func_005F51B8_arg0 *arg0) {
    return arg0->unkB0;
}
