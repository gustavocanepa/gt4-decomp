#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB58_arg0 {
    char pad0[0xC0];
    f32 unkC0;
};

void engine__writeFloatAt0xC0(struct func_0044FB58_arg0 *arg0, f32 fparg0) {
    arg0->unkC0 = fparg0;
}
