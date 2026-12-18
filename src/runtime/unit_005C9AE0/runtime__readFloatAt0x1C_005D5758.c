#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_005D5758_arg0 {
    char pad0[0x1C];
    f32 unk1C;
};

f32 runtime__readFloatAt0x1C_005D5758(struct func_005D5758_arg0 *arg0) {
    return arg0->unk1C;
}
