#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CA2E8_arg0 {
    char pad0[0x5C];
    f32 unk5C;
};

void runtime__writeFloatAt0x5C(struct func_005CA2E8_arg0 *arg0, f32 fparg0) {
    arg0->unk5C = fparg0;
}
