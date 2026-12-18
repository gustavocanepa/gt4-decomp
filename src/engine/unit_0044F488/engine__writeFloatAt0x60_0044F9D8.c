#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F9D8_arg0 {
    char pad0[0x60];
    f32 unk60;
};

void engine__writeFloatAt0x60_0044F9D8(struct func_0044F9D8_arg0 *arg0, f32 fparg0) {
    arg0->unk60 = fparg0;
}
