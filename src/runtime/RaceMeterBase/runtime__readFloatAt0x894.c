#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FE750_arg0 {
    char pad0[0x894];
    f32 unk894;
};

f32 runtime__readFloatAt0x894(struct func_005FE750_arg0 *arg0) {
    return arg0->unk894;
}
