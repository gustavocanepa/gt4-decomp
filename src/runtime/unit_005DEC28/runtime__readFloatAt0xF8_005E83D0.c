#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E83D0_arg0 {
    char pad0[0xF8];
    f32 unkF8;
};

f32 runtime__readFloatAt0xF8_005E83D0(struct func_005E83D0_arg0 *arg0) {
    return arg0->unkF8;
}
