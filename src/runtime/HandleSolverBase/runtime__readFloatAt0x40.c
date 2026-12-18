#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FF680_arg0 {
    char pad0[0x40];
    f32 unk40;
};

f32 runtime__readFloatAt0x40(struct func_005FF680_arg0 *arg0) {
    return arg0->unk40;
}
