#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F968_arg0 {
    u8 pad0[0x44];
    f32 unk44;
};

void engine__writeFloatAt0x44_0044F968(struct func_0044F968_arg0 *arg0, f32 fparg0) {
    arg0->unk44 = fparg0;
}
