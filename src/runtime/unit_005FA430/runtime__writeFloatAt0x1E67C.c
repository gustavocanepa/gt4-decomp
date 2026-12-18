#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD890_arg0 {
    char pad0[0x1E67C];
    f32 unk1E67C;
};

void runtime__writeFloatAt0x1E67C(struct func_005FD890_arg0 *arg0, f32 fparg0) {
    arg0->unk1E67C = fparg0;
}
