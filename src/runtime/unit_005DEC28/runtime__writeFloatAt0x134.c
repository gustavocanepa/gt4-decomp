#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E5CC8_arg0 {
    char pad0[0x134];
    f32 unk134;
};

void runtime__writeFloatAt0x134(struct func_005E5CC8_arg0 *arg0, f32 fparg0) {
    arg0->unk134 = fparg0;
}
