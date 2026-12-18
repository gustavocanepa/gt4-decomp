#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F878_arg0 {
    u8 pad0[0x8];
    f32 unk8;
};

void engine__writeFloatAt0x8(struct func_0044F878_arg0 *arg0, f32 fparg0) {
    arg0->unk8 = fparg0;
}
