#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5168_arg0 {
    char pad0[0x68];
    f32 unk68;
};

f32 runtime__readFloatAt0x68(struct func_005F5168_arg0 *arg0) {
    return arg0->unk68;
}
