#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB68_arg0 {
    char pad0[0xC4];
    f32 unkC4;
};

void engine__writeFloatAt0xC4(struct func_0044FB68_arg0 *arg0, f32 fparg0) {
    arg0->unkC4 = fparg0;
}
