#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E8430_arg0 {
    char pad0[0x104];
    f32 unk104;
};

void runtime__writeFloatAt0x104(struct func_005E8430_arg0 *arg0, f32 fparg0) {
    arg0->unk104 = fparg0;
}
