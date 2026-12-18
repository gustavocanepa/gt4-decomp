#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F8F8_arg0 {
    u8 pad0[0x28];
    f32 unk28;
};

void engine__writeFloatAt0x28(struct func_0044F8F8_arg0 *arg0, f32 fparg0) {
    arg0->unk28 = fparg0;
}
