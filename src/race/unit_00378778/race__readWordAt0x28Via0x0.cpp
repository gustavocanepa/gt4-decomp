#include "types.h"

struct UnkStruct385F20 {
    char pad[0x28];
    s32 unk28;
};

extern "C" s32 race__readWordAt0x28Via0x0(UnkStruct385F20 **arg0) {
    return (*arg0)->unk28;
}
