#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CA2C8_arg0 {
    char pad0[0x20];
    f32 unk20;
};

void runtime__writeFloatAt0x20_005CA2C8(struct func_005CA2C8_arg0 *arg0, f32 fparg0) {
    arg0->unk20 = fparg0;
}
