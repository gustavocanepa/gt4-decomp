#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F958_arg0 {
    u8 pad0[0x40];
    f32 unk40;
};

void engine__writeFloatAt0x40_0044F958(struct func_0044F958_arg0 *arg0, f32 fparg0) {
    arg0->unk40 = fparg0;
}
