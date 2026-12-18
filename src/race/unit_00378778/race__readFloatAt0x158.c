#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00379428_arg0 {
    char pad0[0x158];
    f32 unk158;
};

f32 race__readFloatAt0x158(struct func_00379428_arg0 *arg0) {
    return arg0->unk158;
}
