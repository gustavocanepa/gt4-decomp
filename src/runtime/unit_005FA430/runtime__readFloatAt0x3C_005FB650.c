#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FB650_arg0 {
    char pad0[0x3C];
    f32 unk3C;
};

f32 runtime__readFloatAt0x3C_005FB650(struct func_005FB650_arg0 *arg0) {
    return arg0->unk3C;
}
