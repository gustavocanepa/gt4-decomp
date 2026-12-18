#include "types.h"
struct runtime__readWordAt0x1198Layout {
    char pad0[0x1198];
    s32 unk1198;
};

extern "C" s32 runtime__readWordAt0x1198(struct runtime__readWordAt0x1198Layout *object) {
    return object->unk1198;
}
