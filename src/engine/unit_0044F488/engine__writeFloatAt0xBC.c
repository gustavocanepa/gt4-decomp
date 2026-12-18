#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB48_arg0 {
    char pad0[0xBC];
    f32 unkBC;
};

void engine__writeFloatAt0xBC(struct func_0044FB48_arg0 *arg0, f32 fparg0) {
    arg0->unkBC = fparg0;
}
