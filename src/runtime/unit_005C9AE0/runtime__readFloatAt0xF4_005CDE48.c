#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CDE48_arg0 {
    char pad0[0xF4];
    f32 unkF4;
};

f32 runtime__readFloatAt0xF4_005CDE48(struct func_005CDE48_arg0 *arg0) {
    return arg0->unkF4;
}
