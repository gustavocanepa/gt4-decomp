#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044FB08_arg0 {
    char pad0[0xAC];
    f32 unkAC;
};

void engine__writeFloatAt0xAC(struct func_0044FB08_arg0 *arg0, f32 fparg0) {
    arg0->unkAC = fparg0;
}
