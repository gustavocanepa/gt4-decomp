#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E4938_arg0 {
    char pad0[0x24];
    f32 unk24;
};

void runtime__writeFloatAt0x24_005E4938(struct func_005E4938_arg0 *arg0, f32 fparg0) {
    arg0->unk24 = fparg0;
}
