#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005EA248_arg0 {
    char pad0[0xB4];
    f32 unkB4;
};

void runtime__writeFloatAt0xB4(struct func_005EA248_arg0 *arg0, f32 fparg0) {
    arg0->unkB4 = fparg0;
}
