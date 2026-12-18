#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F978_arg0 {
    u8 pad0[0x48];
    f32 unk48;
};

void engine__writeFloatAt0x48_0044F978(struct func_0044F978_arg0 *arg0, f32 fparg0) {
    arg0->unk48 = fparg0;
}
