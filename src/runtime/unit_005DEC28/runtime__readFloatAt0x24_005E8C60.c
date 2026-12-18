#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E8C60_arg0 {
    char pad0[0x24];
    f32 unk24;
};

f32 runtime__readFloatAt0x24_005E8C60(struct func_005E8C60_arg0 *arg0) {
    return arg0->unk24;
}
