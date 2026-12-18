#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00603D60_arg0 {
    char pad0[0x54];
    f32 unk54;
};

void runtime__writeFloatAt0x54_00603D60(struct func_00603D60_arg0 *arg0, f32 fparg0) {
    arg0->unk54 = fparg0;
}
