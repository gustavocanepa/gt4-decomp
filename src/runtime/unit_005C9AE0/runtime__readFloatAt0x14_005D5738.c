#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D5738_arg0 {
    char pad0[0x14];
    f32 unk14;
};

f32 runtime__readFloatAt0x14_005D5738(struct func_005D5738_arg0 *arg0) {
    return arg0->unk14;
}
