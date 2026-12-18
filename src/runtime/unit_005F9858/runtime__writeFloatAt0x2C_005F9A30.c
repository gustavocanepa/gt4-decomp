#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F9A30_arg0 {
    char pad0[0x2C];
    f32 unk2C;
};

void runtime__writeFloatAt0x2C_005F9A30(struct func_005F9A30_arg0 *arg0, f32 fparg0) {
    arg0->unk2C = fparg0;
}
