#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5180_arg0 {
    char pad0[0x74];
    f32 unk74;
};

f32 runtime__readFloatAt0x74(struct func_005F5180_arg0 *arg0) {
    return arg0->unk74;
}
