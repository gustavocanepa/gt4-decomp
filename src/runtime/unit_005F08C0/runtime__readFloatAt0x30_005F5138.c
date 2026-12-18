#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5138_arg0 {
    char pad0[0x30];
    f32 unk30;
};

f32 runtime__readFloatAt0x30_005F5138(struct func_005F5138_arg0 *arg0) {
    return arg0->unk30;
}
