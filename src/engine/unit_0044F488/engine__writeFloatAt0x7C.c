#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA48_arg0 {
    char pad0[0x7C];
    f32 unk7C;
};

void engine__writeFloatAt0x7C(struct func_0044FA48_arg0 *arg0, f32 fparg0) {
    arg0->unk7C = fparg0;
}
