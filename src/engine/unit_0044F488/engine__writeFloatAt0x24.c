#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F8E8_arg0 {
    u8 pad0[0x24];
    f32 unk24;
};

void engine__writeFloatAt0x24(struct func_0044F8E8_arg0 *arg0, f32 fparg0) {
    arg0->unk24 = fparg0;
}
