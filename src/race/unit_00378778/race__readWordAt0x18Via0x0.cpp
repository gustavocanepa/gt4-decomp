#include "types.h"

struct UnkStruct {
    char pad[0x18];
    s32 unk18;
};

extern "C" s32 race__readWordAt0x18Via0x0(UnkStruct **arg0) {
    return (*arg0)->unk18;
}
