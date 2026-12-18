#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005EA1E8_arg0 {
    char pad0[0xB8];
    f32 unkB8;
};

f32 runtime__readFloatAt0xB8_005EA1E8(struct func_005EA1E8_arg0 *arg0) {
    return arg0->unkB8;
}
