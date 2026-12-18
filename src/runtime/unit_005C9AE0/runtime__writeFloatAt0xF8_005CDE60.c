#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CDE60_arg0 {
    char pad0[0xF8];
    f32 unkF8;
};

void runtime__writeFloatAt0xF8_005CDE60(struct func_005CDE60_arg0 *arg0, f32 fparg0) {
    arg0->unkF8 = fparg0;
}
