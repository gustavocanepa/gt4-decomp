#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB38_arg0 {
    char pad0[0xB8];
    f32 unkB8;
};

void engine__writeFloatAt0xB8(struct func_0044FB38_arg0 *arg0, f32 fparg0) {
    arg0->unkB8 = fparg0;
}
