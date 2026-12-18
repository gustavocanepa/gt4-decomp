#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3D28_arg0 {
    char pad0[0xCF5C];
    f32 unkCF5C;
};

void runtime__writeFloatAt0xCF5C(struct func_005F3D28_arg0 *arg0, f32 fparg0) {
    arg0->unkCF5C = fparg0;
}
