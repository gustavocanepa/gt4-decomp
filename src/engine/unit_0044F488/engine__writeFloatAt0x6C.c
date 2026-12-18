#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA08_arg0 {
    char pad0[0x6C];
    f32 unk6C;
};

void engine__writeFloatAt0x6C(struct func_0044FA08_arg0 *arg0, f32 fparg0) {
    arg0->unk6C = fparg0;
}
