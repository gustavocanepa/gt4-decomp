#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD750_arg0 {
    char pad0[0xF84];
    f32 unkF84;
};

void runtime__writeFloatAt0xF84(struct func_005FD750_arg0 *arg0, f32 fparg0) {
    arg0->unkF84 = fparg0;
}
