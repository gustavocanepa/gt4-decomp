#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F51D8_arg0 {
    char pad0[0xC0];
    f32 unkC0;
};

f32 runtime__readFloatAt0xC0(struct func_005F51D8_arg0 *arg0) {
    return arg0->unkC0;
}
