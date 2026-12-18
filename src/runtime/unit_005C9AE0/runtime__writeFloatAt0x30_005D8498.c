#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D8498_arg0 {
    char pad0[0x30];
    f32 unk30;
};

void runtime__writeFloatAt0x30_005D8498(struct func_005D8498_arg0 *arg0, f32 fparg0) {
    arg0->unk30 = fparg0;
}
