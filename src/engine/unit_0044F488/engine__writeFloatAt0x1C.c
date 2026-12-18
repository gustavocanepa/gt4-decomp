#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F8C8_arg0 {
    u8 pad0[0x1C];
    f32 unk1C;
};

void engine__writeFloatAt0x1C(struct func_0044F8C8_arg0 *arg0, f32 fparg0) {
    arg0->unk1C = fparg0;
}
