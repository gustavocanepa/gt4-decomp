#include "types.h"
struct runtime__readWordAt0x190_005F5D60Layout {
    char pad0[0x190];
    s32 unk190;
};

extern "C" s32 runtime__readWordAt0x190_005F5D60(struct runtime__readWordAt0x190_005F5D60Layout *object) {
    return object->unk190;
}
