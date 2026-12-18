#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F9A8_arg0 {
    char pad0[0x58];
    f32 unk58;
};

void engine__writeFloatAt0x58(struct func_0044F9A8_arg0 *arg0, f32 fparg0) {
    arg0->unk58 = fparg0;
}
