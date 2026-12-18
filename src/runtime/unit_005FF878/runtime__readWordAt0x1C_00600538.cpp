#include "types.h"
struct runtime__readWordAt0x1C_00600538Layout {
    char pad0[0x1C];
    s32 unk1C;
};

extern "C" s32 runtime__readWordAt0x1C_00600538(struct runtime__readWordAt0x1C_00600538Layout *object) {
    return object->unk1C;
}
