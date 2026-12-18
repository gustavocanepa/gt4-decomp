#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3BB8_arg0 {
    char pad0[0xCF44];
    f32 unkCF44;
};

void runtime__writeFloatAt0xCF44(struct func_005F3BB8_arg0 *arg0, f32 fparg0) {
    arg0->unkCF44 = fparg0;
}
