#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00381BE0_arg0 {
    char pad0[0x22C];
    f32 unk22C;
};

f32 race__readFloatAt0x22C(struct func_00381BE0_arg0 *arg0) {
    return arg0->unk22C;
}
