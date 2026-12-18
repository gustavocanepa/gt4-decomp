#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB98_arg0 {
    char pad0[0xD0];
    f32 unkD0;
};

void engine__writeFloatAt0xD0(struct func_0044FB98_arg0 *arg0, f32 fparg0) {
    arg0->unkD0 = fparg0;
}
