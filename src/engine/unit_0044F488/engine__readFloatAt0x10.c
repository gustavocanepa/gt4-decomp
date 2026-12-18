#include "types.h"
void *memcpy(void *, const void *, unsigned int);

struct func_0044F890_arg0 {
    u8 pad0[0x10];
    f32 unk10;
};

f32 engine__readFloatAt0x10(struct func_0044F890_arg0 *arg0) {
    return arg0->unk10;
}
