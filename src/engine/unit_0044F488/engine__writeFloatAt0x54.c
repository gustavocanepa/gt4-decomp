#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F998_arg0 {
    char pad0[0x54];
    f32 unk54;
};

void engine__writeFloatAt0x54(struct func_0044F998_arg0 *arg0, f32 fparg0) {
    arg0->unk54 = fparg0;
}
