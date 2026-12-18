#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA68_arg0 {
    char pad0[0x84];
    f32 unk84;
};

void engine__writeFloatAt0x84(struct func_0044FA68_arg0 *arg0, f32 fparg0) {
    arg0->unk84 = fparg0;
}
