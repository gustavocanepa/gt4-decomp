#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5178_arg0 {
    char pad0[0x6C];
    f32 unk6C;
};

f32 runtime__readFloatAt0x6C(struct func_005F5178_arg0 *arg0) {
    return arg0->unk6C;
}
