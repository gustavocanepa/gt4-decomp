#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F868_arg0 {
    u8 pad0[0x4];
    f32 unk4;
};

void engine__writeFloatAt0x4(struct func_0044F868_arg0 *arg0, f32 fparg0) {
    arg0->unk4 = fparg0;
}
