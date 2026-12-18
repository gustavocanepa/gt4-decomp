#include "types.h"
struct runtime__readWordAt0x190_005F5FC8Layout {
    char pad0[0x190];
    s32 unk190;
};

extern "C" s32 runtime__readWordAt0x190_005F5FC8(struct runtime__readWordAt0x190_005F5FC8Layout *object) {
    return object->unk190;
}
