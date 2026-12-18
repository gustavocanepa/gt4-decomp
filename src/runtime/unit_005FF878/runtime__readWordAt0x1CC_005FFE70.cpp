#include "types.h"
struct runtime__readWordAt0x1CC_005FFE70Layout {
    char pad0[0x1CC];
    s32 unk1CC;
};

extern "C" s32 runtime__readWordAt0x1CC_005FFE70(struct runtime__readWordAt0x1CC_005FFE70Layout *object) {
    return object->unk1CC;
}
