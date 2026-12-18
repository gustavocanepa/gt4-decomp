#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FE740_arg0 {
    char pad0[0x88C];
    f32 unk88C;
};

void runtime__writeFloatAt0x88C(struct func_005FE740_arg0 *arg0, f32 fparg0) {
    arg0->unk88C = fparg0;
}
