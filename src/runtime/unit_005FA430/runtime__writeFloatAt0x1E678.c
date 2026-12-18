#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD880_arg0 {
    char pad0[0x1E678];
    f32 unk1E678;
};

void runtime__writeFloatAt0x1E678(struct func_005FD880_arg0 *arg0, f32 fparg0) {
    arg0->unk1E678 = fparg0;
}
