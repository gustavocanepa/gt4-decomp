#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F6288_arg0 {
    char pad0[0x1D4];
    f32 unk1D4;
};

void runtime__writeFloatAt0x1D4(struct func_005F6288_arg0 *arg0, f32 fparg0) {
    arg0->unk1D4 = fparg0;
}
