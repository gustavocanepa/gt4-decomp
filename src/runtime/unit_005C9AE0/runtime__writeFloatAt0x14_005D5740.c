#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D5740_arg0 {
    char pad0[0x14];
    f32 unk14;
};

void runtime__writeFloatAt0x14_005D5740(struct func_005D5740_arg0 *arg0, f32 fparg0) {
    arg0->unk14 = fparg0;
}
