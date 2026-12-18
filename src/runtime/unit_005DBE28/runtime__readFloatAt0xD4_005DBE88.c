#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005DBE88_arg0 {
    char pad0[0xD4];
    f32 unkD4;
};

f32 runtime__readFloatAt0xD4_005DBE88(struct func_005DBE88_arg0 *arg0) {
    return arg0->unkD4;
}
