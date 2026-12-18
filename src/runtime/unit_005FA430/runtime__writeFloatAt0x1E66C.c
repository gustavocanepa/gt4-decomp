#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD850_arg0 {
    char pad0[0x1E66C];
    f32 unk1E66C;
};

void runtime__writeFloatAt0x1E66C(struct func_005FD850_arg0 *arg0, f32 fparg0) {
    arg0->unk1E66C = fparg0;
}
