#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F9F8_arg0 {
    char pad0[0x68];
    f32 unk68;
};

void engine__writeFloatAt0x68(struct func_0044F9F8_arg0 *arg0, f32 fparg0) {
    arg0->unk68 = fparg0;
}
