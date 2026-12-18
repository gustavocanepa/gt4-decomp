#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F9920_arg0 {
    char pad0[0x38];
    f32 unk38;
};

void runtime__writeFloatAt0x38_005F9920(struct func_005F9920_arg0 *arg0, f32 fparg0) {
    arg0->unk38 = fparg0;
}
