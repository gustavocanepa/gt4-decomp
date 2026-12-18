#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F8A8_arg0 {
    u8 pad0[0x14];
    f32 unk14;
};

void engine__writeFloatAt0x14(struct func_0044F8A8_arg0 *arg0, f32 fparg0) {
    arg0->unk14 = fparg0;
}
