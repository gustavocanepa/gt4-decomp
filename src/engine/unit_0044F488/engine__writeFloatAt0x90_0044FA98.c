#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA98_arg0 {
    char pad0[0x90];
    f32 unk90;
};

void engine__writeFloatAt0x90_0044FA98(struct func_0044FA98_arg0 *arg0, f32 fparg0) {
    arg0->unk90 = fparg0;
}
