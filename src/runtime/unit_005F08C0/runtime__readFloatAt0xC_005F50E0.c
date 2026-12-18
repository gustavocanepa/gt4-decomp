#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F50E0_arg0 {
    char pad0[0xC];
    f32 unkC;
};

f32 runtime__readFloatAt0xC_005F50E0(struct func_005F50E0_arg0 *arg0) {
    return arg0->unkC;
}
