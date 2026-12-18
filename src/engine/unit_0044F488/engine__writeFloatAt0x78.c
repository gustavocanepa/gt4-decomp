#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FA38_arg0 {
    char pad0[0x78];
    f32 unk78;
};

void engine__writeFloatAt0x78(struct func_0044FA38_arg0 *arg0, f32 fparg0) {
    arg0->unk78 = fparg0;
}
