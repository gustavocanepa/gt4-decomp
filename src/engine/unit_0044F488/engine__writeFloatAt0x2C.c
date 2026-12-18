#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F908_arg0 {
    u8 pad0[0x2C];
    f32 unk2C;
};

void engine__writeFloatAt0x2C(struct func_0044F908_arg0 *arg0, f32 fparg0) {
    arg0->unk2C = fparg0;
}
