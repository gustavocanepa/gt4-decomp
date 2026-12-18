#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F8398_arg0 {
    char pad0[0x44];
    f32 unk44;
};

void runtime__writeFloatAt0x44(struct func_005F8398_arg0 *arg0, f32 fparg0) {
    arg0->unk44 = fparg0;
}
