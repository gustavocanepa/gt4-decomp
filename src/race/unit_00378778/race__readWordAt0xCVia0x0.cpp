#include "types.h"

struct UnkStruct {
    char pad[0xC];
    s32 unkC;
};

extern "C" s32 race__readWordAt0xCVia0x0(UnkStruct **arg0) {
    return (*arg0)->unkC;
}
