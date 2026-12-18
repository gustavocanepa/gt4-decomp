#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F898_arg0 {
    u8 pad0[0x10];
    f32 unk10;
};

void engine__writeFloatAt0x10(struct func_0044F898_arg0 *arg0, f32 fparg0) {
    arg0->unk10 = fparg0;
}
