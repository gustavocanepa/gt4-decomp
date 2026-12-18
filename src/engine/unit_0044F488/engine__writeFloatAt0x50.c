#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F9B8_arg0 {
    char pad0[0x50];
    f32 unk50;
};

void engine__writeFloatAt0x50(struct func_0044F9B8_arg0 *arg0, f32 fparg0) {
    arg0->unk50 = fparg0;
}
