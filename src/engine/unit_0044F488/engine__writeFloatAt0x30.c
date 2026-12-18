#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F918_arg0 {
    u8 pad0[0x30];
    f32 unk30;
};

void engine__writeFloatAt0x30(struct func_0044F918_arg0 *arg0, f32 fparg0) {
    arg0->unk30 = fparg0;
}
