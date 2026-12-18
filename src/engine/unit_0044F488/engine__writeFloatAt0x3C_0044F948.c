#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F948_arg0 {
    u8 pad0[0x3C];
    f32 unk3C;
};

void engine__writeFloatAt0x3C_0044F948(struct func_0044F948_arg0 *arg0, f32 fparg0) {
    arg0->unk3C = fparg0;
}
