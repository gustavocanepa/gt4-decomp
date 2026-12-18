#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CA270_arg0 {
    char pad0[0x18];
    f32 unk18;
};

f32 runtime__readFloatAt0x18_005CA270(struct func_005CA270_arg0 *arg0) {
    return arg0->unk18;
}
