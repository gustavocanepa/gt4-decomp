#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FAED0_arg0 {
    char pad0[0x3464];
    f32 unk3464;
};

f32 runtime__readFloatAt0x3464(struct func_005FAED0_arg0 *arg0) {
    return arg0->unk3464;
}
