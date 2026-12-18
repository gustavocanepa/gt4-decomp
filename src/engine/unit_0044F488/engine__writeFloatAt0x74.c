#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA28_arg0 {
    char pad0[0x74];
    f32 unk74;
};

void engine__writeFloatAt0x74(struct func_0044FA28_arg0 *arg0, f32 fparg0) {
    arg0->unk74 = fparg0;
}
