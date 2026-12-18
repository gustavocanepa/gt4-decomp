#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F8D8_arg0 {
    u8 pad0[0x20];
    f32 unk20;
};

void engine__writeFloatAt0x20(struct func_0044F8D8_arg0 *arg0, f32 fparg0) {
    arg0->unk20 = fparg0;
}
