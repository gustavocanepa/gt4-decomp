#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00381BE8_arg0 {
    char pad0[0x230];
    f32 unk230;
};

f32 race__readFloatAt0x230(struct func_00381BE8_arg0 *arg0) {
    return arg0->unk230;
}
