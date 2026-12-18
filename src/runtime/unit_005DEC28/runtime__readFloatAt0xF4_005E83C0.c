#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E83C0_arg0 {
    char pad0[0xF4];
    f32 unkF4;
};

f32 runtime__readFloatAt0xF4_005E83C0(struct func_005E83C0_arg0 *arg0) {
    return arg0->unkF4;
}
