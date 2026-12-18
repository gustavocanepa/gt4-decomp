#include "types.h"
struct runtime__readWordAt0x8_005F7B48Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" s32 runtime__readWordAt0x8_005F7B48(struct runtime__readWordAt0x8_005F7B48Layout *object) {
    return object->unk8;
}
