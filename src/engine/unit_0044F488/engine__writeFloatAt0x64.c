#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F9E8_arg0 {
    char pad0[0x64];
    f32 unk64;
};

void engine__writeFloatAt0x64(struct func_0044F9E8_arg0 *arg0, f32 fparg0) {
    arg0->unk64 = fparg0;
}
