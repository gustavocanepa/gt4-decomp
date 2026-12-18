#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5C48_arg0 {
    char pad0[0x184];
    f32 unk184;
};

void runtime__writeFloatAt0x184(struct func_005F5C48_arg0 *arg0, f32 fparg0) {
    arg0->unk184 = fparg0;
}
