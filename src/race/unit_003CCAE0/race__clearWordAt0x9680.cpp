#include "types.h"

struct func_003D31F8_arg0 {
    char pad0[0x9680];
    s32 unk9680;
};

extern "C" void race__clearWordAt0x9680(struct func_003D31F8_arg0 *arg0) {
    arg0->unk9680 = 0;
}
