#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F7DF8_arg0 {
    char pad0[0x8];
    f32 unk8;
};

f32 runtime__readFloatAt0x8_005F7DF8(struct func_005F7DF8_arg0 *arg0) {
    return arg0->unk8;
}
