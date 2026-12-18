#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CDE50_arg0 {
    char pad0[0xF4];
    f32 unkF4;
};

void runtime__writeFloatAt0xF4_005CDE50(struct func_005CDE50_arg0 *arg0, f32 fparg0) {
    arg0->unkF4 = fparg0;
}
