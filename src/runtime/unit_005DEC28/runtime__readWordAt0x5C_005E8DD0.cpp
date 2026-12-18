#include "types.h"
struct runtime__readWordAt0x5C_005E8DD0Layout {
    char pad0[0x5C];
    s32 unk5C;
};

extern "C" s32 runtime__readWordAt0x5C_005E8DD0(struct runtime__readWordAt0x5C_005E8DD0Layout *object) {
    return object->unk5C;
}
