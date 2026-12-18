#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F6298_arg0 {
    char pad0[0x1D0];
    f32 unk1D0;
};

void runtime__writeFloatAt0x1D0(struct func_005F6298_arg0 *arg0, f32 fparg0) {
    arg0->unk1D0 = fparg0;
}
