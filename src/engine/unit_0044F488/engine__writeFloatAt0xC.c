#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F888_arg0 {
    u8 pad0[0xC];
    f32 unkC;
};

void engine__writeFloatAt0xC(struct func_0044F888_arg0 *arg0, f32 fparg0) {
    arg0->unkC = fparg0;
}
