#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005EAA08_arg0 {
    char pad0[0xF0];
    f32 unkF0;
};

f32 runtime__readFloatAt0xF0(struct func_005EAA08_arg0 *arg0) {
    return arg0->unkF0;
}
