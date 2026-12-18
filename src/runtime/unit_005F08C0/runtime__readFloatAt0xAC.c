#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F51B0_arg0 {
    char pad0[0xAC];
    f32 unkAC;
};

f32 runtime__readFloatAt0xAC(struct func_005F51B0_arg0 *arg0) {
    return arg0->unkAC;
}
