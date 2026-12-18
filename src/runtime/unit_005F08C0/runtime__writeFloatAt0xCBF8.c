#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F4EB0_arg0 {
    char pad0[0xCBF8];
    f32 unkCBF8;
};

void runtime__writeFloatAt0xCBF8(struct func_005F4EB0_arg0 *arg0, f32 fparg0) {
    arg0->unkCBF8 = fparg0;
}
