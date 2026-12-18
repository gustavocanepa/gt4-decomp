#include "types.h"
struct runtime__readWordAt0x44_00602478Layout {
    char pad0[0x44];
    s32 unk44;
};

extern "C" s32 runtime__readWordAt0x44_00602478(struct runtime__readWordAt0x44_00602478Layout *object) {
    return object->unk44;
}
