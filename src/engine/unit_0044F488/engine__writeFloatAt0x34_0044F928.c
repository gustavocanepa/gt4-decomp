#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F928_arg0 {
    u8 pad0[0x34];
    f32 unk34;
};

void engine__writeFloatAt0x34_0044F928(struct func_0044F928_arg0 *arg0, f32 fparg0) {
    arg0->unk34 = fparg0;
}
