#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CDE70_arg0 {
    char pad0[0xFC];
    f32 unkFC;
};

void runtime__writeFloatAt0xFC(struct func_005CDE70_arg0 *arg0, f32 fparg0) {
    arg0->unkFC = fparg0;
}
