#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA78_arg0 {
    char pad0[0x88];
    f32 unk88;
};

void engine__writeFloatAt0x88(struct func_0044FA78_arg0 *arg0, f32 fparg0) {
    arg0->unk88 = fparg0;
}
