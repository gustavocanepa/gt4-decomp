#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F3AA8_arg0 {
    char pad0[0x1BC];
    f32 unk1BC;
};

void runtime__writeFloatAt0x1BC(struct func_005F3AA8_arg0 *arg0, f32 fparg0) {
    arg0->unk1BC = fparg0;
}
