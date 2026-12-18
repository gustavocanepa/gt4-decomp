#include "types.h"

struct UnkStruct {
    char pad[0x14];
    s32 unk14;
};

extern "C" s32 race__readWordAt0x14Via0x0(UnkStruct **arg0) {
    return (*arg0)->unk14;
}
