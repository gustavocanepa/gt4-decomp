#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005CD658_arg0 {
    char pad0[0x118];
    f32 unk118;
};

f32 runtime__readFloatAt0x118(struct func_005CD658_arg0 *arg0) {
    return arg0->unk118;
}
