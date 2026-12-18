#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0037DB48_arg0 {
    char pad0[0x1CC];
    f32 unk1CC;
};

f32 race__readFloatAt0x1CC(struct func_0037DB48_arg0 *arg0) {
    return arg0->unk1CC;
}
