#include "types.h"
struct runtime__readWordAt0x8_005F7E58Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" s32 runtime__readWordAt0x8_005F7E58(struct runtime__readWordAt0x8_005F7E58Layout *object) {
    return object->unk8;
}
