#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00603D78_arg0 {
    char pad0[0x60];
    f32 unk60;
};

f32 runtime__readFloatAt0x60_00603D78(struct func_00603D78_arg0 *arg0) {
    return arg0->unk60;
}
