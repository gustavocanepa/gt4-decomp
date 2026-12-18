#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FAE8_arg0 {
    char pad0[0x94];
    f32 unk94;
};

void engine__writeFloatAt0x94(struct func_0044FAE8_arg0 *arg0, f32 fparg0) {
    arg0->unk94 = fparg0;
}
