#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FAD8_arg0 {
    char pad0[0xA4];
    f32 unkA4;
};

void engine__writeFloatAt0xA4(struct func_0044FAD8_arg0 *arg0, f32 fparg0) {
    arg0->unkA4 = fparg0;
}
