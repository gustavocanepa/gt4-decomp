/* compiler: ee-gcc2.96-no-strict-aliasing */
#include "types.h"

struct Inner {
    char pad[0x1700];
    f32 unk1700;
    char pad2[0x1708 - 0x1700 - 4];
    u16 unk1708;
};

extern "C" f32 func_00364E78(void **arg0, s32 *arg1) {
    *arg1 = (s32)((Inner *)*arg0)->unk1708;
    return ((Inner *)*arg0)->unk1700;
}
