#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F9B00_arg0 {
    char pad0[0x40];
    f32 unk40;
};

void runtime__writeFloatAt0x40_005F9B00(struct func_005F9B00_arg0 *arg0, f32 fparg0) {
    arg0->unk40 = fparg0;
}
