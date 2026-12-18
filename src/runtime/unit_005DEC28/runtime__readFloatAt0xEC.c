#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005EAA00_arg0 {
    char pad0[0xEC];
    f32 unkEC;
};

f32 runtime__readFloatAt0xEC(struct func_005EAA00_arg0 *arg0) {
    return arg0->unkEC;
}
