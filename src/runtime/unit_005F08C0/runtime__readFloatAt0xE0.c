#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F51F8_arg0 {
    char pad0[0xE0];
    f32 unkE0;
};

f32 runtime__readFloatAt0xE0(struct func_005F51F8_arg0 *arg0) {
    return arg0->unkE0;
}
