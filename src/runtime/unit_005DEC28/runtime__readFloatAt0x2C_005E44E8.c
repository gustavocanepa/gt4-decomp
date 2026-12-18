#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E44E8_arg0 {
    char pad0[0x2C];
    f32 unk2C;
};

f32 runtime__readFloatAt0x2C_005E44E8(struct func_005E44E8_arg0 *arg0) {
    return arg0->unk2C;
}
