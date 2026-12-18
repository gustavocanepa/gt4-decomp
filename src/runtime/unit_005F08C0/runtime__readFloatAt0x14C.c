#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F56C8_arg0 {
    char pad0[0x14C];
    f32 unk14C;
};

f32 runtime__readFloatAt0x14C(struct func_005F56C8_arg0 *arg0) {
    return arg0->unk14C;
}
