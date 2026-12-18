#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005E6238_arg0 {
    char pad0[0xBC];
    f32 unkBC;
};

f32 runtime__readFloatAt0xBC(struct func_005E6238_arg0 *arg0) {
    return arg0->unkBC;
}
