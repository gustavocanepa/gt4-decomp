#include "types.h"
struct runtime__readWordAt0x18_005F7438Layout {
    char pad0[0x18];
    s32 unk18;
};

extern "C" s32 runtime__readWordAt0x18_005F7438(struct runtime__readWordAt0x18_005F7438Layout *object) {
    return object->unk18;
}
