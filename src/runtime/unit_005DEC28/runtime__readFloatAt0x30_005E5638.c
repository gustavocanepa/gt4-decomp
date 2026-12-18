#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E5638_arg0 {
    char pad0[0x30];
    f32 unk30;
};

f32 runtime__readFloatAt0x30_005E5638(struct func_005E5638_arg0 *arg0) {
    return arg0->unk30;
}
