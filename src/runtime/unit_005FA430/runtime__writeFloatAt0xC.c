#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FA760_arg0 {
    char pad0[0xC];
    f32 unkC;
};

void runtime__writeFloatAt0xC(struct func_005FA760_arg0 *arg0, f32 fparg0) {
    arg0->unkC = fparg0;
}
