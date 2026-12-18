#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D8478_arg0 {
    char pad0[0x28];
    f32 unk28;
};

void runtime__writeFloatAt0x28_005D8478(struct func_005D8478_arg0 *arg0, f32 fparg0) {
    arg0->unk28 = fparg0;
}
