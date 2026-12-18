#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F8B8_arg0 {
    u8 pad0[0x18];
    f32 unk18;
};

void engine__writeFloatAt0x18(struct func_0044F8B8_arg0 *arg0, f32 fparg0) {
    arg0->unk18 = fparg0;
}
