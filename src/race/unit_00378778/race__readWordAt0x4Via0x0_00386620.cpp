#include "types.h"

struct UnkStruct2 {
    char pad[0x4];
    s32 unk4;
};

extern "C" s32 race__readWordAt0x4Via0x0_00386620(UnkStruct2 **arg0) {
    return (*arg0)->unk4;
}
