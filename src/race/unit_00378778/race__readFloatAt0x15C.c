#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00379430_arg0 {
    char pad0[0x15C];
    f32 unk15C;
};

f32 race__readFloatAt0x15C(struct func_00379430_arg0 *arg0) {
    return arg0->unk15C;
}
