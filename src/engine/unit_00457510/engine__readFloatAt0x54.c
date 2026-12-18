#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_00459DC8_arg0 {
    char pad0[0x54];
    f32 unk54;
};

f32 engine__readFloatAt0x54(struct func_00459DC8_arg0 *arg0) {
    return arg0->unk54;
}
