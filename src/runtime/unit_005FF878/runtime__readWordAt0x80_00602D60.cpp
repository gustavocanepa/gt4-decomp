#include "types.h"
struct runtime__readWordAt0x80_00602D60Layout {
    char pad0[0x80];
    s32 unk80;
};

extern "C" s32 runtime__readWordAt0x80_00602D60(struct runtime__readWordAt0x80_00602D60Layout *object) {
    return object->unk80;
}
