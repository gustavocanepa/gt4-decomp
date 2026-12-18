#include "types.h"
struct runtime__readWordAt0x4_00603898Layout {
    char pad0[0x4];
    s32 unk4;
};

extern "C" s32 runtime__readWordAt0x4_00603898(struct runtime__readWordAt0x4_00603898Layout *object) {
    return object->unk4;
}
