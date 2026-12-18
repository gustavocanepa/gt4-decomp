#include "types.h"
struct runtime__readWordAt0x1CC_005D4C28Layout {
    char pad0[0x1CC];
    s32 unk1CC;
};

extern "C" s32 runtime__readWordAt0x1CC_005D4C28(struct runtime__readWordAt0x1CC_005D4C28Layout *object) {
    return object->unk1CC;
}
