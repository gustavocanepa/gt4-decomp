#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E44D8_arg0 {
    char pad0[0x28];
    f32 unk28;
};

f32 runtime__readFloatAt0x28_005E44D8(struct func_005E44D8_arg0 *arg0) {
    return arg0->unk28;
}
