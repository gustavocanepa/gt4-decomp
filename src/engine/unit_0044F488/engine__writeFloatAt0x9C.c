#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FAB8_arg0 {
    char pad0[0x9C];
    f32 unk9C;
};

void engine__writeFloatAt0x9C(struct func_0044FAB8_arg0 *arg0, f32 fparg0) {
    arg0->unk9C = fparg0;
}
