#include "types.h"
struct runtime__readWordAt0x8_005E3720Layout {
    char pad0[0x8];
    s32 unk8;
};

extern "C" s32 runtime__readWordAt0x8_005E3720(struct runtime__readWordAt0x8_005E3720Layout *object) {
    return object->unk8;
}
