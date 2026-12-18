#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00604430_arg0 {
    char pad0[0x4];
    f32 unk4;
};

void runtime__writeFloatAt0x4(struct func_00604430_arg0 *arg0, f32 fparg0) {
    arg0->unk4 = fparg0;
}
