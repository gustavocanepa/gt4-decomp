#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00603D70_arg0 {
    char pad0[0x5C];
    f32 unk5C;
};

f32 runtime__readFloatAt0x5C_00603D70(struct func_00603D70_arg0 *arg0) {
    return arg0->unk5C;
}
