#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5C28_arg0 {
    char pad0[0x278];
    f32 unk278;
};

void runtime__writeFloatAt0x278(struct func_005F5C28_arg0 *arg0, f32 fparg0) {
    arg0->unk278 = fparg0;
}
