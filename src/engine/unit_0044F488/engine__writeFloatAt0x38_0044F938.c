#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F938_arg0 {
    u8 pad0[0x38];
    f32 unk38;
};

void engine__writeFloatAt0x38_0044F938(struct func_0044F938_arg0 *arg0, f32 fparg0) {
    arg0->unk38 = fparg0;
}
