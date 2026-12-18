#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F988_arg0 {
    char pad0[0x4C];
    f32 unk4C;
};

void engine__writeFloatAt0x4C(struct func_0044F988_arg0 *arg0, f32 fparg0) {
    arg0->unk4C = fparg0;
}
