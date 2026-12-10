/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

struct Inner {
    char pad[0x1704];
    f32 unk1704;
    char pad2[0x170A - 0x1704 - 4];
    u16 unk170A;
};

extern "C" f32 func_00364EB8(Inner **arg0, s32 *arg1) {
    *arg1 = (s32)(*arg0)->unk170A;
    return (*arg0)->unk1704;
}
