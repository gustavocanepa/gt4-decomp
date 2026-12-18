#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005EA308_arg0 {
    char pad0[0xD4];
    f32 unkD4;
};

void runtime__writeFloatAt0xD4_005EA308(struct func_005EA308_arg0 *arg0, f32 fparg0) {
    arg0->unkD4 = fparg0;
}
