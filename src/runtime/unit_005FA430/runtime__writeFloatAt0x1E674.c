#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005FD870_arg0 {
    char pad0[0x1E674];
    f32 unk1E674;
};

void runtime__writeFloatAt0x1E674(struct func_005FD870_arg0 *arg0, f32 fparg0) {
    arg0->unk1E674 = fparg0;
}
