#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005F5188_arg0 {
    char pad0[0xCC];
    f32 unkCC;
};

f32 runtime__readFloatAt0xCC_005F5188(struct func_005F5188_arg0 *arg0) {
    return arg0->unkCC;
}
