#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FAA8_arg0 {
    char pad0[0x98];
    f32 unk98;
};

void engine__writeFloatAt0x98(struct func_0044FAA8_arg0 *arg0, f32 fparg0) {
    arg0->unk98 = fparg0;
}
