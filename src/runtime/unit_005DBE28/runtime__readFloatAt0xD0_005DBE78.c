#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005DBE78_arg0 {
    char pad0[0xD0];
    f32 unkD0;
};

f32 runtime__readFloatAt0xD0_005DBE78(struct func_005DBE78_arg0 *arg0) {
    return arg0->unkD0;
}
