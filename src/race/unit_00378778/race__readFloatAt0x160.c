#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00379438_arg0 {
    char pad0[0x160];
    f32 unk160;
};

f32 race__readFloatAt0x160(struct func_00379438_arg0 *arg0) {
    return arg0->unk160;
}
