#include "types.h"
struct runtime__readWordAt0x9C_005C2150Layout {
    char pad0[0x9C];
    s32 unk9C;
};

extern "C" s32 runtime__readWordAt0x9C_005C2150(struct runtime__readWordAt0x9C_005C2150Layout *object) {
    return object->unk9C;
}
