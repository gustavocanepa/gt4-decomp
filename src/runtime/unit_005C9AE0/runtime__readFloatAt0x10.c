#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D5728_arg0 {
    char pad0[0x10];
    f32 unk10;
};

f32 runtime__readFloatAt0x10(struct func_005D5728_arg0 *arg0) {
    return arg0->unk10;
}
