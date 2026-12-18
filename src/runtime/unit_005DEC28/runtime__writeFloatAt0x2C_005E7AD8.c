#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E7AD8_arg0 {
    char pad0[0x2C];
    f32 unk2C;
};

void runtime__writeFloatAt0x2C_005E7AD8(struct func_005E7AD8_arg0 *arg0, f32 fparg0) {
    arg0->unk2C = fparg0;
}
