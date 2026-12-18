#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA18_arg0 {
    char pad0[0x70];
    f32 unk70;
};

void engine__writeFloatAt0x70(struct func_0044FA18_arg0 *arg0, f32 fparg0) {
    arg0->unk70 = fparg0;
}
